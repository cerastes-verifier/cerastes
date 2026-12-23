#!/usr/bin/env python3
"""Position equality of attribute events and IL attribute entries, with the names too.  usage: events_pos.py <evlog dir>"""
import sys
from collections import Counter
from pathlib import Path
def bare(s):
    return s[2:-2] if len(s) > 4 and s.startswith("__") and s.endswith("__") else s
ALLOWED = {"maybe_unused", "nodiscard", "deprecated", "likely", "unlikely", "unused", "warn_unused_result", "fallthrough"}
ev_total = Counter(); ev_nopos = Counter(); ev_noname = Counter(); ent_total = Counter(); ent_noname = Counter()
masked = Counter(); examples = {}; strict_A = {}; position_only = set()
for f in sorted(Path(sys.argv[1]).rglob("ev-*")):
    lines = [l.split("\t") for l in f.read_text(errors="replace").splitlines()]
    if not lines:
        continue
    test, mode = lines[0][1], lines[0][2]
    events = [l for l in lines[1:] if l[0] == "E" and l[1] == "3"]
    entries = [l for l in lines[1:] if l[0] == "A" and l[2] != "cerastes" and l[7] != "0"
               and l[1] != "0" and not (l[1] == "2" and l[3] == "") and not (l[3] == "__gnu__" and l[2] == "")]
    pos = {tuple(e[7:11]) for e in events}
    pn = {(*e[7:11], bare(e[4])) for e in events}
    ent_pos = {tuple(a[7:11]) for a in entries}
    ent_pn = {(*a[7:11], bare(a[3])) for a in entries}
    all_entries = [l for l in lines[1:] if l[0] == "A" and l[7] != "0"]
    for e in events:
        if e[12] == "own" and e[13] == "1" and (*e[7:11], bare(e[4])) not in ent_pn:
            position_only.add((test, e[6], e[4], "cerastes entry" if any(a[2] == "cerastes" and a[7:9] == e[7:9] for a in all_entries) else "other"))
    for a in entries:
        c = a[12]
        ent_total[c] += 1
        if (*a[7:11], bare(a[3])) not in pn:
            ent_noname[c] += 1
    for e in events:
        c = e[12]
        ev_total[c] += 1
        if tuple(e[7:11]) not in ent_pos:
            ev_nopos[c] += 1
        if (*e[7:11], bare(e[4])) not in ent_pn:
            ev_noname[c] += 1
            if tuple(e[7:11]) in ent_pos:
                masked[(c, bare(e[3]), bare(e[4]))] += 1
                examples.setdefault((c, bare(e[3]), bare(e[4])), (test, e[6]))
            if c == "own" and not (bare(e[3]) in ("", "gnu") and bare(e[4]) in ALLOWED):
                strict_A.setdefault(test, set()).add(((e[3] + "::" if e[3] else "") + e[4], int(e[6])))
print("source-attribute IL entries by class:", dict(ent_total), "; with no event of the same name at the position:", dict(ent_noname))
print("attribute events by class:", dict(ev_total))
print("  no IL entry at the position:", dict(ev_nopos))
print("  no IL entry of the same name at the position:", dict(ev_noname))
print("  of those, another entry stands at the position (a position-only match would hide them):", sum(masked.values()))
for k, n in sorted(masked.items()):
    print("    ", n, k, examples[k])
print("row A matched by position AND name:", len(strict_A), "files")
for t in sorted(strict_A):
    print("    ", t, sorted(strict_A[t])[:6], "+%d" % (len(strict_A[t]) - 6) if len(strict_A[t]) > 6 else "")
print("own events that a match on (seq, column) alone takes for kept, but no entry of that name stands at the whole position:", len(position_only))
for x in sorted(position_only):
    print("    ", x)
