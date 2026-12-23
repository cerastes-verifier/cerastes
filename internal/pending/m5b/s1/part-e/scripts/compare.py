#!/usr/bin/env python3
"""Compare two phases' outputs.  usage: compare.py <dir of the phase outputs> <a> <b>
The rejection texts' first line (the command, which names the binary) is left out; nothing else is mapped.
The names that differ are written to <dir>/lists/<a>-<b>-<kind>.txt."""
import sys
from pathlib import Path
O = Path(sys.argv[1]); A, B = sys.argv[2], sys.argv[3]
(O / "lists").mkdir(exist_ok=True)
def files(d):
    return {str(p.relative_to(d)): p for p in d.rglob("*") if p.is_file() and p.name not in (".regen.lock", "MANIFEST")}
for kind, skip in (("vpr", 0), ("rej-out", 1), ("extra", 1), ("list", 0), ("probes", 0)):
    a, b = files(O / f"{A}-{kind}"), files(O / f"{B}-{kind}")
    if not a or not b:
        print(f"{kind}: MISSING outputs ({A} {len(a)}, {B} {len(b)})")
        continue
    gone, new = sorted(set(a) - set(b)), sorted(set(b) - set(a))
    diff = [n for n in sorted(set(a) & set(b))
            if a[n].read_bytes().split(b"\n", skip)[-1] != b[n].read_bytes().split(b"\n", skip)[-1]]
    print(f"{kind}: {A} {len(a)} {B} {len(b)} gone {len(gone)} new {len(new)} differ {len(diff)}")
    lines = [f"gone {n}" for n in gone] + [f"new {n}" for n in new] + [f"differ {n}" for n in diff]
    (O / "lists" / f"{A}-{B}-{kind}.txt").write_text("".join(line + "\n" for line in lines))
    for line in lines[:15]:
        print("   ", line)
