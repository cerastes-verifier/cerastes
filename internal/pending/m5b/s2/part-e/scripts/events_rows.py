#!/usr/bin/env python3
"""Rows P and Pc in verify mode from the event logs, by the test's expectation.  usage: events_rows.py <evlog dir> <lane>"""
import sys
from collections import Counter, defaultdict
from pathlib import Path
L = sys.argv[2].rstrip("/") + "/"
sys.path.insert(0, L + "scripts")
import run_tests as rt
P = defaultdict(set); Pc = defaultdict(set); seen = defaultdict(int)
for f in sorted(Path(sys.argv[1]).rglob("ev-*")):
    lines = [l.split("\t") for l in f.read_text(errors="replace").splitlines()]
    if not lines or lines[0][2] != "verify":
        continue
    path = lines[0][1]
    test = path[len(L):] if path.startswith(L) else path
    if not test.startswith(("tests/", "doc/")):
        test = "probe:" + test
    seen[test] += 1
    for e in lines[1:]:
        if e[0] != "E" or e[1] == "3":
            continue
        where = e[5][len(L):] if e[5].startswith(L) else e[5]
        ev = ({"0": "__COUNTER__", "1": "_Pragma", "2": "__pragma"}[e[1]], where, int(e[6]), e[12], e[15])
        P[test].add(ev)
        if e[14] == "1":
            Pc[test].add(ev)
def kind(test):
    if test.startswith("probe:"):
        return "probe"
    e = rt.read_header(Path(L + test))
    return e.kind if isinstance(e, rt.Expectation) else "header-only"
print("files whose back end ran in verify mode, by expectation:", dict(Counter(kind(t) for t in seen)))
for name, row in (("P", P), ("Pc", Pc)):
    by = defaultdict(list)
    for t in row:
        by[kind(t)].append(t)
    print(f"\n== row {name}: {len(row)} files:", {k: len(v) for k, v in by.items()})
    for k in ("verified", "error", "header-only"):
        ts = by.get(k, [])
        if not ts:
            continue
        own = [t for t in ts if any(e[3] != "system" for e in row[t])]
        print(f"-- {k}: {len(ts)} files refused; with an event in an own or library file: {len(own)}")
        headers = Counter()
        for t in ts:
            for e in row[t]:
                if e[3] == "system":
                    headers[e[1]] += 1
        for h, n in headers.most_common(12):
            print(f"     system header {h}: {n} (event, file) pairs")
        for t in sorted(own):
            print("     own:", t, sorted(e for e in row[t] if e[3] != "system")[:3])
    for t in sorted(by.get("rejected", [])) + sorted(by.get("probe", [])):
        if name == "Pc":
            print("     ", kind(t), t)
