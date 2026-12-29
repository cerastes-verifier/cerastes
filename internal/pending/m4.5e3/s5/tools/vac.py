#!/usr/bin/env python3
"""vacuity probes: in each fixture whose header is `verified`, `assert false //VAC` before the closing brace of every METHOD
body and, in a loop body, before the loop's closing brace; every probe must be reported"""
import os, re, sys
src, out = sys.argv[1], sys.argv[2]
os.makedirs(out, exist_ok=True)
for f in sorted(os.listdir(src)):
    if not f.endswith(".vpr"):
        continue
    L = open(os.path.join(src, f)).read().split("\n")
    if L[0] != "// expect: verified":
        continue
    res, n, in_m, pending = [], 0, False, False
    for l in L:
        if l.startswith("method "):
            pending = True
        elif l.startswith("function ") or l.startswith("domain "):
            pending = False
        if pending and l == "{":
            in_m, pending = True, False
        if in_m and l == "}":
            res.append("  assert false //VAC"); n += 1; in_m = False
        elif in_m and l == "  }" and any(x.startswith("  while ") for x in res[-400:]) and not res[-1].strip().startswith("}"):
            res.append("    assert false //VAC"); n += 1
        res.append(l)
    res[0] = f"// expect: errors {n}"
    open(os.path.join(out, f.replace(".vpr", "_vac.vpr")), "w").write("\n".join(res))
    print(f, n)
