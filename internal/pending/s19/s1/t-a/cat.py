#!/usr/bin/env python3
# cat.py <name>...: for each Silicon error of an edited run, the category and message the base's map gives the same row (found by its text in the unedited .vpr)
import re, sys, os
D = os.path.dirname(os.path.abspath(__file__))
for n in sys.argv[1:]:
    base = n.split(".")[0]
    edited = open(f"{D}/run/{n}.d/program.vpr").read().split("\n")
    orig = open(f"{D}/vpr/{base}.vpr").read().split("\n")
    rows = [l.split("\t") for l in open(f"{D}/vpr/{base}.vpr.map").read().split("\n") if l]
    print("==", n)
    for e in open(f"{D}/run/{n}.d/out.txt"):
        m = re.match(r"\s*\[\d+\].*\.vpr@(\d+)\.", e)
        if not m:
            continue
        row = edited[int(m.group(1)) - 1]
        meth = lambda ls, i: next((ls[k].split("(")[0] for k in range(i, -1, -1) if ls[k].startswith("method ")), "")
        em = meth(edited, int(m.group(1)) - 1)
        hits = [i + 1 for i, l in enumerate(orig) if l == row and meth(orig, i) == em]
        if not hits:
            strip = lambda s: re.sub(r"amt__\d+|cap__\d+|perm\(lvloc\([^?]*?\)\.lv\) / \d+", "X", s)
            hits = [i + 1 for i, l in enumerate(orig) if strip(l) == strip(row) and meth(orig, i) == em]
        for h in hits[:2]:
            found = [r for r in rows if r[0] == str(h)]
            for r in found[:2]:
                print(f"  {r[1] if len(r) > 1 else ''} {r[2]} c:{r[4]}:{r[5]} {r[6][:200]}")
        if not hits:
            print("  no row found", row[:150])
