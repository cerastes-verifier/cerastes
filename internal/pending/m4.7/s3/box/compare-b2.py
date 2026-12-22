#!/usr/bin/env python3
"""Byte compare of base-* and b2-* (.vpr, .map, raw rejection outputs).  usage: compare-3b.py <build/m47s3>"""
import sys
from pathlib import Path
O = Path(sys.argv[1])
for kind in ("vpr", "rej-out"):
    a = {str(p.relative_to(O / f"base-{kind}")): p for p in (O / f"base-{kind}").rglob("*") if p.is_file() and p.name != ".regen.lock"}
    b = {str(p.relative_to(O / f"b2-{kind}")): p for p in (O / f"b2-{kind}").rglob("*") if p.is_file() and p.name != ".regen.lock"}
    gone, new = sorted(set(a) - set(b)), sorted(set(b) - set(a))
    diff = [n for n in sorted(set(a) & set(b)) if a[n].read_bytes() != b[n].read_bytes()]
    ext = {}
    for n in new:
        ext[n.rsplit(".", 1)[-1]] = ext.get(n.rsplit(".", 1)[-1], 0) + 1
    print(f"{kind}: base {len(a)} b2 {len(b)} gone {len(gone)} new {len(new)} {ext} differ {len(diff)}")
    for n in gone:
        print("    gone", n)
    for n in diff:
        print("    differ", n)
    for n in new:
        print("    new", n)
