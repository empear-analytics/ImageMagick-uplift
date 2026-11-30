#!/usr/bin/env python3
"""Compare a file's OpenMP-enabled machine code before and after a step, per function.

    python3 tools/omp_obj_modulo.py FILE CALLER HELPER [REV]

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
    the next section directive), with every local label (`L...`, `lC...`) numbered away,
    and requires
      (1) every function on both sides other than CALLER, CALLER's outlined parallel
          regions (`CALLER._omp_fn.N`) and HELPER to be the same instruction text;
      (2) the functions present after but not before to be HELPER alone (or nothing,
          when HELPER already existed: a reuse step);
      (3) no function present before to be missing after, except CALLER's outlined
          regions renumbered;
    and prints MODULO-IDENTICAL and exits 0, or DIFFERENT with the functions that broke
    the rule, and exits 1.

It also prints how many outlined OpenMP functions each side holds, so a reader sees that
the regions were compiled (a file with none is not an OpenMP comparison and the script
says so). CALLER and HELPER themselves are not compared: their text is checked by
refactor_guard.py and the recipe's own checks, as for obj_modulo.sh.
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
FUNC = re.compile(r"^(_[A-Za-z_][\w.]*):$")


def compiler():
    """$GCC, or the newest Homebrew gcc-1N."""
    cands = sorted(f for f in os.listdir("/opt/homebrew/bin") if re.fullmatch(r"gcc-1\d", f))
    return os.environ.get("GCC") or "/opt/homebrew/bin/" + (cands or ["gcc-16"])[-1]


def compile_side(src_text, rel, outdir):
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
           "-I" + cand, "-I" + ROOT, "-I" + os.path.join(cand, "config"),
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


def ends_function(line):
    return line.startswith("\t.section") or line.startswith("\t.text")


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
    return funcs


def compare(fa, fb, caller, helper):
    """The rule's violations: functions other than CALLER, its regions and HELPER that
    differ, appear or vanish."""
    def own(f):
        return f in ("_" + caller, "_" + helper) or \
            f.startswith("_" + caller + "._omp_fn.")
    problems = [f"{f[1:]} differs" for f in sorted(set(fa) & set(fb))
                if not own(f) and fa[f] != fb[f]]
    problems += [f"{f[1:]} is new" for f in sorted(set(fb) - set(fa)) if not own(f)]
    problems += [f"{f[1:]} is gone" for f in sorted(set(fa) - set(fb)) if not own(f)]
    same = sum(1 for f in set(fa) & set(fb) if not own(f))
    return problems, same


def assemble_both(rel, rev):
    before_text = subprocess.run(["git", "-C", ROOT, "show", f"{rev}:{rel}"],
                                 capture_output=True, text=True, check=True).stdout
    after_text = open(os.path.join(ROOT, rel)).read()
    tmp = tempfile.mkdtemp()
    try:
        a = compile_side(before_text, rel, os.path.join(tmp, "before"))
        b = compile_side(after_text, rel, os.path.join(tmp, "after"))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return a, b


def report(rel, caller, helper, asm):
    a, b = asm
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
    problems, same = compare(fa, fb, caller, helper)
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
