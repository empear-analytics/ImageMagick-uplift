#!/usr/bin/env python3
"""Check a Recipe ES step: a selection over an enumeration split by value ranges.

  range_split_check.py ENTRY ENUMTYPE ENUMHEADER FILE [FILE ...] [--rev REV]

ENTRY is the function the callers call (CompositeChannelColor); FILE are the files that hold
ENTRY and every function it reaches (its range functions, the leaf selections and a Recipe SD
chain), read as committed at REV (default HEAD) and as they are in the working tree; a FILE
that does not exist on one side is read as empty there. ENUMTYPE is the enumeration the
selections control on, ENUMHEADER the header that declares it (its enumerators must carry no
explicit value).

The script models what each function does with the controlling variable `e` (bound once as
`const ENUMTYPE e = ...;` or a parameter): a body is a run of guards
`if (e <= L) { ...; return; }`, `if (e == L) { ...; return; }` or `if (e > L) { ...; return; }`,
then either a call `F(args);`, one `switch (e)` whose groups are runs of labels and the body
after them, or the leaf's own statements (a switch-less leaf, Recipe ES step 9); a guard body or
group body that is only `F(args);` (and its `return;` or `break;`) passes on to F, any other is
a leaf. A leaf is compared as its statements with the final `break;` or `return;` dropped,
`break;` read as `return;` (no group holds a loop or a nested `switch`), every `const` local
replaced by its initialiser (so `(*pixel)=Dc;` under `Dc = tile->Dc` equals
`(*pixel)=tile->Dc;`), and the declarations of the other locals it names. For every
value of `e` it follows ENTRY to the leaf that runs, on both sides, and prints OK when the
leaf bodies are the same token stream for every value, where the values are every
enumerator, one below the lowest and one above the highest, and the extremes of a 32-bit
`int` and `unsigned int` (the guards compare under both readings: an enumeration with no
negative enumerator may be `unsigned int`, C11 6.7.2.2p4). Between two adjacent constants
the guards and labels cannot tell values apart, so these values cover every 32-bit value.
It also requires every call in the chain to pass the caller's parameters by name, in order.

It checks the routing and the bindings a leaf reads; unused locals are left to the build
(`-Wunused`), and the rest to `refactor_guard.py` and the oracle.
"""
import re
import subprocess
import sys

def tokens(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.findall(r"[A-Za-z_]\w*|\d[\w.]*|<=|>=|==|!=|->|&&|\|\||\S", text)

def read(path, rev):
    if rev is None:
        try:
            return open(path).read()
        except FileNotFoundError:
            return ""
    r = subprocess.run(["git", "show", "%s:%s" % (rev, path)], capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else ""

def enum_values(header, typ):
    t = open(header).read()
    end = t.index("} %s;" % typ)
    body = t[t.rindex("typedef enum", 0, end):end]
    body = re.sub(r"/\*.*?\*/", " ", body, flags=re.S)
    names = re.findall(r"\b([A-Za-z_]\w*)\b\s*(=)?", body[body.index("{"):])
    vals = {}
    for i, (n, eq) in enumerate(names):
        if eq:
            raise SystemExit("range_split_check: %s carries an explicit value" % n)
        vals[n] = i
    return vals

def functions(text):
    """{name: (params, body tokens)} for every `static void name(...) { ... }`; a parameter
    written `magick_unused(p)` is read as `p`."""
    out = {}
    for m in re.finditer(r"^static void (\w+)\(", text, flags=re.M):
        i = m.end(); depth = 1
        while depth:
            if text[i] == "(": depth += 1
            elif text[i] == ")": depth -= 1
            i += 1
        plist = re.sub(r"magick_unused\((\w+)\)", r"\1", text[m.end():i - 1])
        j = i
        while text[j] in " \t\n": j += 1
        if text[j] != "{": continue
        start = j + 1; i = start; depth = 1
        while depth:
            if text[i] == "{": depth += 1
            elif text[i] == "}": depth -= 1
            i += 1
        params = [p.strip().split()[-1].lstrip("*") for p in plist.split(",")]
        out[m.group(1)] = (params, tokens(text[start:i - 1]))
    return out

def block(toks, i):
    """index after the balanced {...} starting at toks[i] == '{'."""
    depth = 0
    while True:
        if toks[i] == "{": depth += 1
        elif toks[i] == "}":
            depth -= 1
            if depth == 0: return i + 1
        i += 1

KEYWORDS = {"if", "else", "return", "break", "switch", "case", "default", "for", "while", "do",
            "goto", "continue", "sizeof"}


def statement_end(t, i):
    """index after the statement starting at t[i] (a declaration, an expression statement or
    a braced block)."""
    if t[i] == "{": return block(t, i)
    depth = 0
    while True:
        if t[i] in "([{": depth += 1
        elif t[i] in ")]}": depth -= 1
        elif t[i] == ";" and depth == 0: return i + 1
        i += 1


def is_declaration(t, i):
    if t[i] == "const": return True
    return (re.match(r"^[A-Za-z_]\w*$", t[i]) is not None and t[i] not in KEYWORDS
            and i + 1 < len(t) and (re.match(r"^[A-Za-z_]\w*$", t[i + 1]) is not None or t[i + 1] == "*")
            and t[i + 1] not in KEYWORDS)


def declarations(t, i, env):
    """read the declarations from t[i] into env {name: (const, type, init)}; skip
    magick_unreferenced(p); return the index of the first other statement."""
    while i < len(t):
        if t[i] == "magick_unreferenced":
            i = statement_end(t, i); continue
        if not is_declaration(t, i): return i
        k = statement_end(t, i)
        toks = t[i:k - 1]
        parts = []; depth = 0; cur = []
        for x in toks:
            if x in "([{": depth += 1
            elif x in ")]}": depth -= 1
            if x == "," and depth == 0: parts.append(cur); cur = []
            else: cur.append(x)
        parts.append(cur)
        first = parts[0]
        eq = first.index("=") if "=" in first else len(first)
        nm = eq - 1
        base = first[:first.index("*")] if "*" in first[:nm] else first[:nm]
        for part in [first[len(base):]] + parts[1:]:
            eq = part.index("=") if "=" in part else len(part)
            prefix = part[:eq - 1]
            decl = tuple(base) + tuple(prefix)
            if "*" in prefix:
                const = "const" in prefix[len(prefix) - prefix[::-1].index("*"):]
            else:
                const = "const" in base
            env[part[eq - 1]] = (const, decl, tuple(part[eq + 1:]))
        i = k
    return i


def leaf_form(stmts, env):
    """the comparable form of a leaf: statements and the bindings they read."""
    env = dict(env)
    s = list(stmts)
    i = declarations(s, 0, env)
    s = s[i:]
    if s[-2:] in (["break", ";"], ["return", ";"]): s = s[:-2]
    if "break" in s and set(s) & {"for", "while", "do", "switch"}:
        raise SystemExit("range_split_check: break inside a loop or switch of a leaf")
    s = ["return" if x == "break" else x for x in s]

    def subst(toks, seen):
        out = []
        for k, x in enumerate(toks):
            prev = toks[k - 1] if k else ""
            if x in env and env[x][0] and prev not in (".", "->") and x not in seen:
                out += subst(list(env[x][2]), seen | {x})
            else:
                out.append(x)
        return out
    s = subst(s, frozenset())
    names = sorted(n for n in set(s) if n in env and not env[n][0])
    tail = []
    for n in names:
        tail += ["|", n] + list(env[n][1]) + ["="] + subst(list(env[n][2]), frozenset())
    return tuple(s + tail)


class Model:
    def __init__(self, funcs, var, vals):
        self.funcs, self.var, self.vals = funcs, var, vals
    def call_of(self, toks, caller):
        """F(args); with args the caller's parameters in order -> F, else None."""
        if len(toks) < 4 or not re.match(r"^[A-Za-z_]\w*$", toks[0]) or toks[1] != "(" or toks[-1] != ";" or toks[-2] != ")":
            return None
        if toks[0] not in self.funcs: return None
        args = [a for a in toks[2:-2] if a != ","]
        if args != self.funcs[caller][0]:
            raise SystemExit("range_split_check: %s calls %s with %s" % (caller, toks[0], args))
        return toks[0]
    def run(self, name, v, key, depth=0):
        if depth > 50: raise SystemExit("range_split_check: call depth")
        params, t = self.funcs[name]
        env = {}
        i = declarations(t, 0, env)
        while i < len(t):
            if t[i] == "if" and t[i + 1:i + 3] == ["(", self.var] and t[i + 3] in ("<=", "==", ">"):
                # if ( e OP L ) { ... return ; }
                if t[i + 5] != ")" or t[i + 6] != "{":
                    raise SystemExit("range_split_check: %s: unexpected if" % name)
                op, lim = t[i + 3], self.vals[t[i + 4]]
                j = block(t, i + 6)
                inner = t[i + 7:j - 1]
                if inner[-2:] != ["return", ";"]:
                    raise SystemExit("range_split_check: %s: guard without return" % name)
                taken = {"<=": key(v) <= lim, "==": key(v) == lim, ">": key(v) > lim}[op]
                if taken:
                    f = self.call_of(inner[:-2], name)
                    if f is not None: return self.run(f, v, key, depth + 1)
                    return leaf_form(inner, env)
                i = j
            elif t[i] == "switch" and t[i + 1:i + 4] == ["(", self.var, ")"]:
                j = block(t, i + 4)
                if j != len(t): raise SystemExit("range_split_check: %s: statements after switch" % name)
                return self.switch(name, t[i + 5:j - 1], v, key, depth, env)
            else:
                k = statement_end(t, i)
                f = self.call_of(t[i:k], name)
                if f is not None:
                    if k != len(t):
                        raise SystemExit("range_split_check: %s: statements after %s" % (name, f))
                    return self.run(f, v, key, depth + 1)
                return leaf_form(t[i:], env)
        return ("nothing",)
    def switch(self, name, t, v, key, depth, env):
        groups = []; i = 0
        while i < len(t):
            labels = []
            while i < len(t) and t[i] in ("case", "default"):
                if t[i] == "case": labels.append(t[i + 1]); i += 3
                else: labels.append("default"); i += 2
            j = i
            while j < len(t) and t[j] not in ("case", "default"):
                if t[j] == "{": j = block(t, j)
                else: j += 1
            groups.append((labels, t[i:j])); i = j
        hit = None
        for labels, body in groups:
            for l in labels:
                if l != "default" and self.vals[l] == key(v): hit = body
        if hit is None:
            for labels, body in groups:
                if "default" in labels: hit = body
        if hit is None: return ("nothing",)
        b = hit[1:-1] if hit and hit[0] == "{" and block(hit, 0) == len(hit) else hit
        if b[-2:] == ["break", ";"]:
            f = self.call_of(b[:-2], name)
            if f is not None: return self.run(f, v, key, depth + 1)
        return leaf_form(b, env)

def main():
    args = sys.argv[1:]; rev = "HEAD"
    if "--rev" in args:
        k = args.index("--rev"); rev = args[k + 1]; del args[k:k + 2]
    entry, typ, header, files = args[0], args[1], args[2], args[3:]
    vals = enum_values(header, typ)
    sides = []
    for r in (rev, None):
        funcs = {}
        for f in files: funcs.update(functions(read(f, r)))
        if entry not in funcs: raise SystemExit("range_split_check: no %s" % entry)
        var = None; f = entry; seen = set()
        while var is None and f in funcs and f not in seen:
            # the first `if (` or `switch (` of the entry, or of the function it calls
            seen.add(f); t = funcs[f][1]; nxt = None
            for i in range(len(t) - 2):
                if t[i] in ("switch", "if") and t[i + 1] == "(": var = t[i + 2]; break
                if nxt is None and t[i] in funcs and t[i + 1] == "(": nxt = t[i]
            f = nxt
        sides.append(Model(funcs, var, vals))
    lo, hi = min(vals.values()), max(vals.values())
    signed = list(range(lo - 1, hi + 2)) + [-2**31, 2**31 - 1]
    unsigned = list(range(lo, hi + 2)) + [2**31, 2**32 - 1]
    bad = 0; n = 0
    for name, values, key in (("signed", signed, lambda v: v), ("unsigned", unsigned, lambda v: v % 2**32)):
        for v in values:
            a = sides[0].run(entry, v, key); b = sides[1].run(entry, v, key); n += 1
            if a != b:
                bad += 1
                print("DIFFERENT %s %d: %s | %s" % (name, v, " ".join(a)[:80], " ".join(b)[:80]))
    print("range_split_check: %d values, %d differ" % (n, bad))
    print("OK" if bad == 0 else "DIFFERENT")
    sys.exit(1 if bad else 0)

main()
