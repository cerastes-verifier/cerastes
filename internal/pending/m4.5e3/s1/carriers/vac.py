#!/usr/bin/env python3
"""vac.py SRC.vpr DST.vpr guard|true LINE...   in the first `forall q0` of each line: the guard D of `D ==> E` becomes `((D) && (0 == 1))`
(guard), or the consequent E becomes `(0 == 0)` (true).  D, E: the two sides of the quantifier body's first top-level `==>`."""
import sys, re
src, dst, mode = sys.argv[1:4]
L = open(src).read().split("\n")
for n in map(int, sys.argv[4:]):
    s = L[n - 1]
    i = s.index("forall q0")
    start = s.index("}", s.index("{", i)) + 2
    depth, imp, end = 0, None, len(s)
    for k in range(start, len(s)):
        c = s[k]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth < 0:
                end = k
                break
        elif depth == 0 and imp is None and s.startswith(" ==> ", k):
            imp = k
    assert imp is not None, f"line {n}: no top-level ==> in the quantifier body"
    d, e = s[start:imp], s[imp + 5:end]
    new = f"(({d}) && (0 == 1)) ==> {e}" if mode == "guard" else f"{d} ==> (0 == 0)"
    L[n - 1] = s[:start] + new + s[end:]
    print(f"L{n} {mode}: D={len(d)} chars, E={len(e)} chars, E ends ...{e[-70:]}; rest after body: {s[end:][:30]!r}")
open(dst, "w").write("\n".join(L))
