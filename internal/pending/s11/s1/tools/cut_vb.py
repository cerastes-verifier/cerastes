#!/usr/bin/env python3
"""V-B's prediction, second cut (table T-B, record 0065 item 19b): read off Part A's Viper.

usage: cut_vb.py <vpr dir> [--per-site]     prints `<name> <sites>` for every program or case listed
(a `.vpr` of a regeneration names `<test>.<mode>.vpr`; a self-test directory names its cases)

Rule.  A file is listed when a line of a loop's places (starting `invariant `, `if ` or `assert forperm `) has a
CONJUNCT `(block_of(X) != block_of(Y))` (an operand of `&&`; the right side of `==>` is not one: it is either
already null-tested or stands under the other place's own guard) and either
  token     the line names a `.tok` slot, and `(Y != null)` occurs in the method (sites 1 and 2: token place
            against token place), or
  part      Y is the first slot of a heap array part of the method (some invariant quantifies an `acc` over
            `loc(block_of(Y), k)` under an antecedent that has `!= null`; an array's place stands unguarded), and
            the line either quantifies (site 3: part against part) or is a value place's (no `.tok`, no
            quantifier; site 4: a value place against a heap array part)."""
import re
import sys
from pathlib import Path


def balanced(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j + 1
    raise ValueError("unbalanced: " + s[:100])


def conjuncts(line):
    """(X, Y) for every `(block_of(X) != block_of(Y))` that is an operand of `&&`"""
    for m in re.finditer(r"\(block_of\(", line):
        e1 = balanced(line, m.start() + 1 + len("block_of"))
        if not line.startswith(" != block_of(", e1):
            continue
        k = e1 + len(" != block_of")
        e2 = balanced(line, k)
        if not line.startswith(")", e2):
            continue
        before, after = line[:m.start()], line[e2 + 1:]
        if before.endswith("==> ") or not (before.endswith("&& ") or after.startswith(" &&")):
            continue
        yield line[m.start() + len("(block_of("):e1 - 1], line[k + 1:e2 - 1]


def part_slots(lines):
    """the Y of every guarded quantified `acc` over `loc(block_of(Y), k)`"""
    out = set()
    for l in lines:
        if not l.startswith("invariant ") or " acc(loc(block_of(" not in l:
            continue
        m = re.search(r"==> \(?forall \w+: Int :: \{ loc\(block_of\(", l)
        if not m or "!= null" not in l[:m.start()]:
            continue
        i = m.end()
        e = balanced(l, i - 1)
        out.add(l[i:e - 1])
    return out


def sites_of(text):
    found = set()
    for method in re.split(r"(?m)^(?=method )", text):
        lines = [l.strip() for l in method.splitlines()]
        parts = part_slots(lines)
        for l in lines:
            if "block_of" not in l or not l.startswith(("invariant ", "if ", "assert forperm ")):
                continue
            tok, quant = ".tok" in l, "forall " in l
            for _, y in conjuncts(l):
                if tok and f"({y} != null)" in method:
                    found.add("token")
                elif y in parts and quant:
                    found.add("part")
                elif y in parts and not tok:
                    found.add("value-part")
    return found


def name_of(rel):
    return re.sub(r"\.c(?:\+\+)?\w+\.vpr$", "", rel) if re.search(r"\.c(?:\+\+)?\w+\.vpr$", rel) else rel


def listed(root):
    out = {}
    for f in sorted(root.rglob("*.vpr")):
        s = sites_of(f.read_text())
        if s:
            out.setdefault(name_of(f.relative_to(root).as_posix()), set()).update(s)
    return out


def main(argv):
    for name, s in sorted(listed(Path(argv[0])).items()):
        print(name + (" " + ",".join(sorted(s)) if "--per-site" in argv else ""))


if __name__ == "__main__":
    main(sys.argv[1:])
