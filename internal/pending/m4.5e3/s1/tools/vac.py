#!/usr/bin/env python3
"""vacuity probes: in each verified fixture, `assert false //VAC` before the closing brace of every method body
(and, in a loop body, before the loop's closing brace); every one must be reported"""
import os, re, sys
src_dir, out_dir = sys.argv[1], sys.argv[2]
for f in sorted(os.listdir(src_dir)):
    if not f.endswith(".vpr"):
        continue
    L = open(os.path.join(src_dir, f)).read().split("\n")
    if L[0] != "// expect: verified":
        continue
    out, n, in_m = [], 0, False
    for i, l in enumerate(L):
        if l == "{":
            in_m = True
        if in_m and (l == "}" or l == "  }"):
            # `  }` closes a loop body or an if: probe loop bodies and method ends, not `if` arms that already end a path
            out.append(("    " if l == "  }" else "  ") + "assert false //VAC")
            n += 1
            if l == "}":
                in_m = False
        out.append(l)
    out[0] = f"// expect: errors {n}"
    open(os.path.join(out_dir, f.replace(".vpr", "_vac.vpr")), "w").write("\n".join(out))
    print(f, n)
