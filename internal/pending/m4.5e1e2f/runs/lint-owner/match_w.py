#!/usr/bin/env python3
"""match_w.py (lane lint root): fixtures still needing entries (list file argv[1], one path per line) vs the W regeneration (build/e1e2f-j1-regen) stripped of the witness: byte-equal -> print the file."""
import hashlib, re, sys
from pathlib import Path
WIT = re.compile(r" ?// cerastes:struct-types[^\n]*")
idx = {}
for root in ("build/e1e2f-j1-regen", "build/e1e2f-j1-vir"):
    for p in Path(root).rglob("*.vpr"):
        s = WIT.sub("", p.read_text())
        idx.setdefault(hashlib.sha1(s.encode()).hexdigest(), []).append(str(p))
for f in open(sys.argv[1]).read().split():
    h = hashlib.sha1(Path(f).read_bytes()).hexdigest()
    print(f, "|", "; ".join(idx.get(h, [])) or "NO MATCH")
