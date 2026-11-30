#!/usr/bin/env python3
"""Compare a file's OpenMP-enabled machine code before and after a step, per function.

    python3 tools/omp_obj_modulo.py FILE CALLER HELPER[,HELPER...] [REV]

The owner's ruling of 2026-11-30 (AGENTS.md, answers to PR #139) lets code that no oracle
case reaches take guard-level steps inside OpenMP regions, with "the OpenMP-build object
comparison (an -fopenmp build, tools/obj_modulo.sh or obj_identical.sh) standing in for
omp_compare". obj_modulo.sh compiles with the oracle candidate's flags, which leave OpenMP
out (`--disable-openmp`), so the pragmas and the outlined region functions are not in its
object code. This script is the same comparison in an OpenMP build: it compiles FILE as
committed at REV (default HEAD) and as it is in the working tree with Homebrew gcc
(`gcc-16`, the compiler of tools/omp_compare.sh's OpenMP -O2 builds) at `-O2 -fopenmp
-g0`, the oracle candidate's HDRI Q16 configuration, __LINE__ and __FILE__ pinned, to
assembly (`-S`: on this Mac gcc's assembler driver needs an x86_64 xcrun; the assembly is
the compiler's whole output, so nothing is lost). Then

  - the same assembly text: prints IDENTICAL and exits 0;
  - otherwise splits both into functions (a global label `_name:` up to the next one or
    the next section switch, `.cstring` and `.const` included, so that the string
    literals the assembler gathers are no function's code), with every local label
    (`L...`, `lC...`) numbered away and the alignment padding after a function's last
    instruction left out (it moves with the next function's boundary),
    and requires
      (1) every function on both sides other than CALLER, CALLER's outlined parallel
          regions (`CALLER._omp_fn.N`) and HELPER to be the same instruction text;
      (2) the functions present after but not before to be HELPER alone (or nothing,
          when HELPER already existed: a reuse step), and HELPER's outlined regions
          (`HELPER._omp_fn.N`) when the step moved a whole parallel region from CALLER
          into HELPER (ruling (a) of 2026-11-30 and its afternoon answer);
      (3) no function present before to be missing after, except CALLER's outlined
          regions renumbered or moved;
      (4) the file's string directives (`.ascii`, `.asciz`) to be the same multiset;
    and prints MODULO-IDENTICAL and exits 0, or DIFFERENT with the functions that broke
    the rule, and exits 1. For each outlined region of HELPER it also says whether its
    instructions are those of one of CALLER's regions before (owner names aside); a
    region moved whole usually differs there, since what it receives from the
    enclosing frame (the shared variables' addresses) is laid out anew, so this line
    is information for the reader, not part of the verdict.

HDRS=1 compiles the REV side against REV's own MagickCore headers (extracted from git),
as obj_identical.sh's HDRS=1 does: the proof for a step that changes a header its
includer compiles (run it on the including .c file).

It also prints how many outlined OpenMP functions each side holds, so a reader sees that
the regions were compiled (a file with none is not an OpenMP comparison and the script
says so). CALLER and HELPER themselves are not compared: their text is checked by
refactor_guard.py and the recipe's own checks, as for obj_modulo.sh.

HELPER may be a comma-separated list, for a step that adds several functions at once (a
generic row function with its adapters, Recipe GR): each listed name is read as HELPER
above. When the string directives differ, the directives found on one side only are
printed, so a reader sees which literal changed (an `assert`'s function name, say).
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections import Counter

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
FUNC = re.compile(r"^(_[A-Za-z_][\w.]*):$")


def compiler():
    """$GCC, or the newest Homebrew gcc-1N."""
    cands = sorted(f for f in os.listdir("/opt/homebrew/bin") if re.fullmatch(r"gcc-1\d", f))
    return os.environ.get("GCC") or "/opt/homebrew/bin/" + (cands or ["gcc-16"])[-1]


def compile_side(src_text, rel, outdir, hdrs=None):
    cand = os.path.join(ROOT, "build-oracle", "cand")
    base = os.path.basename(rel)
    os.makedirs(outdir)
    with open(os.path.join(outdir, base), "w") as f:
        f.write(src_text)
    out = os.path.join(outdir, "out.s")
    cmd = [compiler(), "-S", "-O2", "-fopenmp", "-g0", "-w",
           "-Wno-builtin-macro-redefined", "-D__LINE__=0", '-D__FILE__="pp"',
           "-DHAVE_CONFIG_H", "-D_REENTRANT", "-pthread", "-D_FILE_OFFSET_BITS=64",
           "-DMAGICKCORE_HDRI_ENABLE=1", "-DMAGICKCORE_QUANTUM_DEPTH=16",
           "-DMAGICKCORE_CHANNEL_MASK_DEPTH=32",
           "-I" + cand] + (["-I" + hdrs] if hdrs else []) + [
           "-I" + ROOT, "-I" + os.path.join(cand, "config"),
           "-I" + os.path.join(ROOT, os.path.dirname(rel)),
           "-idirafter", "/opt/homebrew/include",
           "-idirafter", "/opt/homebrew/include/freetype2",
           "-o", out, base]
    r = subprocess.run(cmd, cwd=outdir, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise SystemExit("omp_obj_modulo: BUILD FAILED")
    return open(out).read()


def normalise(line):
    """A line of a function's body with its local label numbers removed."""
    if re.match(r"^[Ll]\w*\d+:$", line):
        return "L:"
    return re.sub(r"\b[Ll][A-Za-z]*\d+\b", "L", line)


SECTION = re.compile(r"^\t\.(section|text|cstring|const|data|literal\d+|bss|zerofill)\b")
PADDING = re.compile(r"^\t\.((p2)?align|globl)\b")


def ends_function(line):
    """A section switch: what follows (string literals, tables) is no function's code."""
    return SECTION.match(line) is not None


def trimmed(body):
    """The body without the alignment padding after its last instruction, which moves
    with the next function's boundary (as obj_modulo.sh leaves it out)."""
    while body and PADDING.match(body[-1]):
        body = body[:-1]
    return body


def functions(asm):
    """{global label: its normalised body lines} for every function of the assembly."""
    funcs, name = {}, None
    for line in asm.split("\n"):
        m = FUNC.match(line)
        if m:
            name = m.group(1)
            funcs[name] = []
        elif ends_function(line):
            name = None
        elif name is not None and line.strip():
            funcs[name].append(normalise(line))
    return {f: trimmed(b) for f, b in funcs.items()}


def literals(asm):
    """The multiset of string directives (`.ascii`, `.asciz`) of
    the file: a changed string literal shows here, though no function holds it."""
    return Counter(normalise(line) for line in asm.split("\n")
                   if re.match(r"^\t\.(ascii|asciz)\b", line))


def owned_by(f, names):
    """f is one of the named functions or one of their outlined regions."""
    return f in names or any(f.startswith(n + "._omp_fn.") for n in names)


def compare(fa, fb, caller, helpers):
    """The rule's violations: functions other than CALLER, its regions and the HELPERs
    that differ, appear or vanish."""
    names = ["_" + n for n in [caller] + helpers]

    def own(f):
        return owned_by(f, names)
    problems = [f"{f[1:]} differs" for f in sorted(set(fa) & set(fb))
                if not own(f) and fa[f] != fb[f]]
    problems += [f"{f[1:]} is new" for f in sorted(set(fb) - set(fa)) if not own(f)]
    problems += [f"{f[1:]} is gone" for f in sorted(set(fa) - set(fb)) if not own(f)]
    same = sum(1 for f in set(fa) & set(fb) if not own(f))
    return problems, same


def moved_region(body, owner):
    """An outlined region's body with its owner's name read as one placeholder, so a
    region a step moved whole from CALLER into HELPER compares with its old self."""
    return [line.replace("_" + owner + "._omp_fn.", "_OWNER._omp_fn.") for line in body]


def rev_headers(rev, tmp):
    """REV's MagickCore headers, extracted under tmp/hdrs (HDRS=1, as in obj_identical.sh)."""
    hdrs = os.path.join(tmp, "hdrs")
    os.makedirs(hdrs)
    names = subprocess.run(["git", "-C", ROOT, "ls-tree", "-r", "--name-only", rev, "--",
                            "MagickCore"], capture_output=True, text=True,
                           check=True).stdout.split()
    archive = subprocess.run(["git", "-C", ROOT, "archive", rev] +
                             [n for n in names if n.endswith(".h")],
                             capture_output=True, check=True).stdout
    subprocess.run(["tar", "-x", "-C", hdrs], input=archive, check=True)
    return hdrs


def assemble_both(rel, rev):
    before_text = subprocess.run(["git", "-C", ROOT, "show", f"{rev}:{rel}"],
                                 capture_output=True, text=True, check=True).stdout
    after_text = open(os.path.join(ROOT, rel)).read()
    tmp = tempfile.mkdtemp()
    try:
        hdrs = rev_headers(rev, tmp) if os.environ.get("HDRS") else None
        a = compile_side(before_text, rel, os.path.join(tmp, "before"), hdrs)
        b = compile_side(after_text, rel, os.path.join(tmp, "after"))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return a, b


def report_moved_regions(fa, fb, caller, helpers):
    """Say, for each outlined region of a helper, which region of the caller it was."""
    for helper in helpers:
        report_helper_regions(fa, fb, caller, helper)


def report_helper_regions(fa, fb, caller, helper):
    """Say, for each outlined region of one helper, which region of the caller it was."""
    for f in sorted(f for f in fb if f.startswith("_" + helper + "._omp_fn.")):
        twins = [g[1:] for g in sorted(fa) if g.startswith("_" + caller + "._omp_fn.")
                 and moved_region(fa[g], caller) == moved_region(fb[f], helper)]
        print(f"  {f[1:]}: " + (f"the same instructions as {', '.join(twins)} before"
                                if twins else "matches no region of the caller before"))


def report_literals(la, lb):
    """The string directives found on one side only."""
    for side, diff in (("before", la - lb), ("after", lb - la)):
        for line, n in sorted(diff.items()):
            print(f"  string only {side} (x{n}): {line.strip()}")


STRING_LABEL = re.compile(r'^((?:___func__|l\.str)\.\d+):\n\t\.ascii (".*")$', re.M)


def canonical_string_labels(asm):
    """Each string label (`l.str.N`, an assert's expression, and `___func__.N`, its
    function name) renamed after the string it holds: gcc numbers them in order, so one
    assert moving to another function renumbers every later one, though no reference
    changes the string it reaches. The strings themselves are still compared, as
    literals()."""
    for label, text in STRING_LABEL.findall(asm):
        asm = re.sub(re.escape(label) + r"(?![\w.])", "<" + text + ">", asm)
    return asm


def problems_of(a, b, caller, helpers):
    """The rule's violations over the two assemblies, with the moved regions and the
    differing literals printed; and how many other functions compared the same."""
    fa, fb = functions(a), functions(b)
    problems, same = compare(fa, fb, caller, helpers)
    report_moved_regions(fa, fb, caller, helpers)
    if literals(a) != literals(b):
        report_literals(literals(a), literals(b))
        problems.append("the file's string literals differ")
    return problems, same


def report(rel, caller, helper, asm):
    a, b = (canonical_string_labels(side) for side in asm)
    fa, fb = functions(a), functions(b)
    omp_a = [f for f in fa if "._omp_fn." in f]
    omp_b = [f for f in fb if "._omp_fn." in f]
    print(f"outlined OpenMP functions: {len(omp_a)} before, {len(omp_b)} after")
    if not omp_b:
        print(f"NOT AN OPENMP COMPARISON: {rel} has no parallel region in this build")
        return 2
    if a == b:
        print(f"IDENTICAL {rel} (gcc -O2 -fopenmp assembly, {len(fb)} functions)")
        return 0
    problems, same = problems_of(a, b, caller, helper.split(","))
    if problems:
        print(f"DIFFERENT {rel}")
        print("\n".join("  " + p for p in problems))
        return 1
    print(f"MODULO-IDENTICAL {rel}: {same} other functions the same instructions "
          f"(gcc -O2 -fopenmp); {caller}, its outlined regions and {helper} not compared")
    return 0


def main(argv):
    if len(argv) not in (4, 5):
        raise SystemExit(__doc__)
    rel, caller, helper = argv[1], argv[2], argv[3]
    rev = argv[4] if len(argv) == 5 else "HEAD"
    return report(rel, caller, helper, assemble_both(rel, rev))


if __name__ == "__main__":
    sys.exit(main(sys.argv))
