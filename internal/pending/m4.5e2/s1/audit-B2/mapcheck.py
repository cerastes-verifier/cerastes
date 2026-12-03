#!/usr/bin/env python3
# audit B2 item 3: every changed .map line between round B's build (e2-jb1) and this one (e2-a03) must be the old line with
# " beyond one past the end of " replaced by " before the start or beyond one past the end of ", in a message whose address
# text is a `+`/`-` form (`forms `X + k`` / `forms `X - k``), never a `&x[i]` form.
import glob, re, sys
bad = 0
total = 0
for d in sorted(glob.glob(sys.argv[1] + "/*.mapdiff")):
    old = [l[2:] for l in open(d) if l.startswith("< ")]
    new = [l[2:] for l in open(d) if l.startswith("> ")]
    if len(old) != len(new):
        print(d, "unequal", len(old), len(new)); bad += 1; continue
    for o, n in zip(old, new):
        total += 1
        exp = o.replace(" beyond one past the end of ", " before the start or beyond one past the end of ")
        m = re.search(r"forms `([^`]*)`", o)
        if n != exp or o == n or m is None or m.group(1).startswith("&") or not re.search(r" [+-] ", m.group(1)):
            print(d, "UNEXPECTED\n  -", o.rstrip(), "\n  +", n.rstrip()); bad += 1
print("changed lines:", total, "unexpected:", bad)
