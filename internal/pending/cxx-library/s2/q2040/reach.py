#!/usr/bin/env python3
"""Step 8: names and macros for the scan of the tests.  names.tsv: every name of the table that is not intrinsic-internal, with
its kinds.  reach.tsv: a macro that is not itself in the list, whose definition closure (either side) holds a name that is
(kinds 1a or 2): using it reaches the name."""
import collections, pickle
from common import *

rows = [l.rstrip("\n").split("\t") for l in open(ME / "table.tsv")][1:]
kinds = {r[0]: r[1] for r in rows}
with open(ME / "work/names.tsv", "w") as f:
    for r in rows:
        if (r[3] != "intrinsic-internal" and any(k in r[1] for k in ("1a[", "2[")) and not r[2]
                and not r[0].lower().startswith(("cerastes_", "__cerastes"))):
            f.write(f"{r[0]}\t{r[1].split('[')[0]}\n")
hard = {r[0] for r in rows if ("2[" in r[1] or "1a[" in r[1]) and r[3] != "intrinsic-internal" and not r[2]
        and not r[0].lower().startswith(("cerastes_", "__cerastes"))}
reach = collections.defaultdict(set)
for pair in PAIRS:
    p = WORK / f"reps-{pair[0]}-{pair[1]}.pickle"
    if not p.exists():
        continue
    for n, fc, cc, us in pickle.loads(p.read_bytes()):
        if n in hard:
            continue
        inside = {m for cl in (fc, cc) for m, _ in cl if m != n and m in hard}
        if inside:
            reach[n] |= inside
with open(ME / "work/reach.tsv", "w") as f:
    for n, s in sorted(reach.items()):
        f.write(f"{n}\t{','.join(sorted(s))}\n")
print(len(reach), "macros reach a listed name")
