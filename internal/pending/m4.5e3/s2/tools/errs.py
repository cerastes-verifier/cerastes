#!/usr/bin/env python3
"""print each Silicon error of <file>.vpr.out with the method it stands in and the row's trailing //TAG"""
import re, sys
for f in sys.argv[1:]:
    src = open(f).read().split("\n")
    out = open(f + ".out").read()
    print("==", f.split("/")[-1], "|", src[0])
    for m in re.finditer(r"^\s+\[\d+\] (.{0,60}).*?@(\d+)\.\d+(?:--\d+\.\d+)?\)\s*$", out, re.M):
        ln = int(m.group(2))
        meth = next((re.match(r"method (\w+)", src[i]).group(1) for i in range(ln - 1, -1, -1) if src[i].startswith("method ")), "?")
        tag = re.search(r"//[^/]*$", src[ln - 1])
        kw = src[ln - 1].strip().split(" ")[0]
        print(f"   L{ln} {meth}: {kw} {tag.group(0) if tag else ''} :: {m.group(1)}")
