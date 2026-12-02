#!/usr/bin/env python3
"""match_all.py (lane lint root, read only): every scripts/testdata/**/*.vpr that holds NO witness comment and whose W counterpart (build/e1e2f-j1-vir by name via the byte-equal base file, or build/e1e2f-j1-regen by strip-equality) HAS one.
Prints `fixture | counterpart | witnessed|none`."""
import hashlib, re, sys
from pathlib import Path
WIT = re.compile(r" ?// cerastes:struct-types[^\n]*")
idx = {}
for root in ("build/e1e2f-j1-vir", "build/e1e2f-j1-regen"):
    for p in Path(root).rglob("*.vpr"):
        t = p.read_text()
        idx.setdefault(hashlib.sha1(WIT.sub("", t).encode()).hexdigest(), []).append((str(p), "cerastes:struct-types" in t))
n = w = 0
for f in sorted(Path("scripts/testdata").rglob("*.vpr")):
    t = f.read_text()
    if "cerastes:struct-types" in t:
        continue
    n += 1
    h = hashlib.sha1(t.encode()).hexdigest()
    ms = idx.get(h, [])
    wit = [m for m in ms if m[1]]
    if wit:
        w += 1
        print(f, "|", wit[0][0], "| witnessed")
    elif ms:
        pass
    else:
        print(f, "| NO MATCH")
print("fixtures without a comment:", n, "of which with a witnessed byte-equal counterpart:", w)
