#!/usr/bin/env python3
"""plant.py SRC.vpr DST.vpr PLANT...   PLANT = <line>~<old>~<new>[~<count>]  (1-based line of SRC; every occurrence in the line is
replaced; fails unless <old> occurs, and exactly <count> times where given).  Prints the planted text around the first change."""
import sys
src, dst = sys.argv[1], sys.argv[2]
L = open(src).read().split("\n")
for spec in sys.argv[3:]:
    parts = spec.split("~")
    n, old, new = int(parts[0]), parts[1], parts[2]
    s = L[n - 1]
    c = s.count(old)
    assert c > 0, f"line {n}: `{old}` does not occur"
    if len(parts) > 3:
        assert c == int(parts[3]), f"line {n}: {c} occurrences, not {parts[3]}"
    i = s.find(old)
    L[n - 1] = s.replace(old, new)
    print(f"L{n} x{c}: ...{L[n-1][max(0,i-60):i+len(new)+60]}...")
open(dst, "w").write("\n".join(L))
