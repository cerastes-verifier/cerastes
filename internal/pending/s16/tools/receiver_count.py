#!/usr/bin/env python3
"""V-B's list, cut by rule from the baseline (S16 plan section 1; written again after S11's step 4b,
`internal/pending/s11/s1/edg-backend-b-report-2.md`; no verifier).

usage: receiver_count.py <vpr dir> <self-test dir> <lists dir> [--conjuncts <out file>]

Rule, per method of a Viper file.  A conjunct `(A != B)` of two references that
  * is an operand of `&&` in the antecedent of a loop's `invariant <antecedent> ==> <body>` line (the value guard of a
    loop's place; a conjunct under `==>` is a null-tested one and is not counted),
  * compares two reference expressions (not `block_of`/`lvloc` pairs, not `null`/`none`/`write`, not a user comparison:
    those are `(... ? 1 : 0) != 0`),
  * has two different roots (through `member`, `loc` and the temporaries that only hold such a chain),
  * has a B (the other side: the lowering writes `this != other`) whose root O the method compares with `null`
    (`O != null` or `O == null`) and that is not a global's own address.
Forms: `residual` A a plain reference and B a member of O (`x != loc(member(p, k), 0)`; an outcome could change);
`member-member`, `member-plain` (A a member, B plain) and `plain-plain` are text only (`member_inv`, `loc_nonnull`,
`y == null` gives `x != null`, which the guard holds).

vb-list.txt: the programs (one per source file, modes merged) with such a conjunct in any of their `.vpr` files;
vb-selftest.txt: the self-test cases by the same rule.  `--conjuncts` lists each (file, method, form, A, B, O)."""
import re
import sys
from collections import Counter
from pathlib import Path

PLAIN = re.compile(r"^[A-Za-z_]\w*$")
CALLS = ("loc(", "member(")


def matching(s, i):
    """index of the ')' or ']' that closes the bracket at s[i]"""
    d = 0
    for j in range(i, len(s)):
        if s[j] in "([":
            d += 1
        elif s[j] in ")]":
            d -= 1
            if d == 0:
                return j
    raise ValueError("unbalanced: " + s[:200])


def top_split(s, op):
    """s split at each occurrence of ` op ` outside all brackets"""
    parts, d, start, i, sep = [], 0, 0, 0, f" {op} "
    while i < len(s):
        c = s[i]
        if c in "([":
            d += 1
        elif c in ")]":
            d -= 1
        elif d == 0 and s.startswith(sep, i):
            parts.append(s[start:i])
            i += len(sep)
            start = i
            continue
        i += 1
    parts.append(s[start:])
    return parts


def strip_outer(s):
    s = s.strip()
    while s.startswith("(") and matching(s, 0) == len(s) - 1:
        s = s[1:-1].strip()
    return s


def conjuncts(s):
    """the leaves of a `&&` tree"""
    s = strip_outer(s)
    parts = top_split(s, "&&")
    if len(parts) == 1:
        return [s]
    out = []
    for p in parts:
        out += conjuncts(p)
    return out


def is_chain(e):
    """e is one call `loc(..)`, `member(..)` or `block_of(..)` as a whole (not a field read off one, which is a loaded value)"""
    return e.startswith(CALLS + ("block_of(",)) and matching(e, e.index("(")) == len(e) - 1


def is_reference(e):
    """a variable, a field read of one (a loaded pointer) or a `loc`/`member` chain"""
    if e in ("null", "none", "write", "true", "false") or re.match(r"^-?\d", e):
        return False
    if is_chain(e):
        return not e.startswith("block_of(")
    return PLAIN.match(e) is not None or re.match(r"^[\w().,\- ]+\.v_\w+$", e) is not None


def first_argument(e):
    """the first argument of `f(a, b)`"""
    inner = e[e.index("(") + 1:-1]
    d = 0
    for i, c in enumerate(inner):
        if c in "([":
            d += 1
        elif c in ")]":
            d -= 1
        elif c == "," and d == 0:
            return inner[:i].strip()
    return inner.strip()


def expand(e, temps, seen=()):
    """e with a temporary that only holds a `loc`/`member` chain replaced by the chain"""
    if e in temps and e not in seen:
        return expand(temps[e], temps, seen + (e,))
    return e


def root_of(e, temps, seen=()):
    """(root, is_member): the root variable or loaded value of a receiver, and whether a `member` stands on the way"""
    e = expand(e, temps)
    member = False
    while is_chain(e):
        member = member or e.startswith("member(")
        e = expand(first_argument(e), temps)
    return e, member


ASSIGN = re.compile(r"^\s*(t__\w+) := (.*)$")


def temporaries(lines):
    """temporaries with exactly one assignment whose right side is a loc/member chain"""
    seen = Counter()
    value = {}
    for line in lines:
        m = ASSIGN.match(line)
        if m:
            seen[m.group(1)] += 1
            value[m.group(1)] = m.group(2).strip()
    return {t: v for t, v in value.items() if seen[t] == 1 and is_chain(v)}


def methods(text):
    """(name, lines) of each method"""
    name, lines = None, []
    for line in text.splitlines():
        m = re.match(r"^(?:method|function|predicate) (\w+)", line)
        if m:
            if name is not None:
                yield name, lines
            name, lines = m.group(1), []
        if name is not None:
            lines.append(line)
    if name is not None:
        yield name, lines


def global_address(o):
    """a global's own address or a string literal's: `loc(GB_g__0(), 0)`, whose root is the block constant `X()`"""
    return o.endswith("()")


def disjointnesses(text):
    """(method, form, A, B, O) of each counted conjunct"""
    out = set()
    for name, lines in methods(text):
        temps = temporaries(lines)
        body = "\n".join(lines)
        for line in lines:
            s = line.strip()
            if not s.startswith("invariant "):
                continue
            parts = top_split(s[len("invariant "):], "==>")
            if len(parts) < 2:
                continue
            for leaf in conjuncts(parts[0]):
                sides = top_split(leaf, "!=")
                if len(sides) != 2:
                    continue
                a, b = (strip_outer(x) for x in sides)
                if not (is_reference(a) and is_reference(b)):
                    continue
                ra, ma = root_of(a, temps)
                rb, mb = root_of(b, temps)
                if ra == rb or global_address(rb):
                    continue
                if f"({rb} != null)" not in body and f"({rb} == null)" not in body:
                    continue
                if mb and not ma:
                    form = "residual"
                elif mb and ma:
                    form = "member-member"
                elif ma:
                    form = "member-plain"
                else:
                    form = "plain-plain"
                out.add((name, form, a, b, rb))
    return sorted(out)


def program(rel):
    return re.sub(r"\.c(?:\+\+)?\w*\.vpr$", "", rel) if rel.endswith(".vpr") else rel


def scan(directory, key):
    """{key: [(file, method, form, A, B, O)]} over every .vpr under directory"""
    found = {}
    units = {}
    for f in sorted(directory.rglob("*.vpr")):
        text = f.read_text()
        rel = f.relative_to(directory).as_posix()
        k = key(rel)
        units.setdefault(k, [False, False])
        units[k][0] |= "field tok" in text
        units[k][1] |= "while (" in text
        if "invariant " not in text:
            continue
        rows = disjointnesses(text)
        if rows:
            found.setdefault(k, []).extend((rel,) + r for r in rows)
    return found, units


def kind_of(name):
    if name.startswith("tests/long/"):
        return "long"
    if name.startswith("doc/"):
        return "docs"
    return "tests"


def main(argv):
    args = argv[1:]
    out_file = None
    if "--conjuncts" in args:
        i = args.index("--conjuncts")
        out_file = Path(args[i + 1])
        del args[i:i + 2]
    if len(args) != 3:
        print(__doc__)
        return 2
    vpr, st, lists = Path(args[0]), Path(args[1]), Path(args[2])
    lists.mkdir(parents=True, exist_ok=True)
    found, units = scan(vpr, program)
    cases, _ = scan(st, lambda rel: rel)
    (lists / "vb-list.txt").write_text("".join(p + "\n" for p in sorted(found)))
    (lists / "vb-selftest.txt").write_text("".join(c + "\n" for c in sorted(cases)))
    heap = [p for p in found if units[p][0]]
    residual = [p for p, rows in found.items() if any(r[2] == "residual" for r in rows)]
    print(f"programs: {len(units)}, heap units {sum(u[0] for u in units.values())}, "
          f"with a loop {sum(u[0] and u[1] for u in units.values())}")
    print(f"changed by a uniform null test: {len(found)}  (heap units {len(heap)}, without a heap call "
          f"{len(found) - len(heap)}; {dict(sorted(Counter(map(kind_of, found)).items()))})")
    print(f"  residual form (an outcome could change): {len(residual)}  "
          f"(heap {sum(units[p][0] for p in residual)}; {dict(sorted(Counter(map(kind_of, residual)).items()))})")
    print(f"  text only: {len(found) - len(residual)}")
    print(f"self-test cases: {len(cases)}  (residual form "
          f"{sum(any(r[2] == 'residual' for r in rows) for rows in cases.values())})")
    forms = Counter(r[2] for rows in found.values() for r in rows)
    print(f"conjuncts by form over the programs' files: {dict(sorted(forms.items()))}")
    if out_file:
        with out_file.open("w") as h:
            for k, rows in sorted(found.items()) + sorted(cases.items()):
                for r in rows:
                    h.write("\t".join(r) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
