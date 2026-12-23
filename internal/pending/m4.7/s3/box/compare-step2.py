#!/usr/bin/env python3
"""Compare base and series outputs.  The rejection texts differ in their first line (the command: the binary), which is
left out; nothing else is mapped.  usage: compare.py <dir of base-* and series-*>"""
import sys
from pathlib import Path
O = Path(sys.argv[1])
for kind, skip in (("rej-out", 1), ("list", 0), ("vpr", 0)):
    a = {str(p.relative_to(O / f"base-{kind}")): p for p in (O / f"base-{kind}").rglob("*") if p.is_file() and p.name != ".regen.lock"}
    b = {str(p.relative_to(O / f"series-{kind}")): p for p in (O / f"series-{kind}").rglob("*") if p.is_file() and p.name != ".regen.lock"}
    gone, new = sorted(set(a) - set(b)), sorted(set(b) - set(a))
    diff = [n for n in sorted(set(a) & set(b))
            if a[n].read_bytes().split(b"\n", skip)[-1] != b[n].read_bytes().split(b"\n", skip)[-1]]
    ext = {}
    for n in a:
        ext[n.rsplit(".", 1)[-1]] = ext.get(n.rsplit(".", 1)[-1], 0) + 1
    print(f"{kind}: base {len(a)} series {len(b)} gone {len(gone)} new {len(new)} differ {len(diff)} by-suffix {ext if kind == 'vpr' else ''}")
    for n in (gone + new + diff)[:20]:
        print("   ", n)
