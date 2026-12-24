#!/usr/bin/env python3
"""Read the event logs the probe back end wrote (CERASTES_EVLOG).  usage: events.py <evlog dir> <lane>
Prints: the preprocessing events (row P, Pc) by test and by file class; the attribute events by name and class; whether
each IL attribute entry that is not cerastes's has an event at its position; the events without an entry; row A's set."""
import sys
from collections import Counter, defaultdict
from pathlib import Path
logs = Path(sys.argv[1]); lane = sys.argv[2].rstrip("/") + "/"
ALLOWED = {"maybe_unused", "nodiscard", "deprecated", "likely", "unlikely", "unused", "warn_unused_result", "fallthrough"}
KIND = {0: "__COUNTER__", 1: "_Pragma", 2: "__pragma", 3: "attribute"}
def bare(s):
    return s[2:-2] if len(s) > 4 and s.startswith("__") and s.endswith("__") else s
def rel(p):
    return p[len(lane):] if p.startswith(lane) else p
def cls(path, given):
    if given != "walk":
        return given
    p = rel(path)
    if p.startswith("third_party/vlibc/include/vlibc/") or "library_fixture" in p:
        return "library"
    if p.startswith("/") or p.startswith("include/"):
        return "system"
    return "own"
pp = defaultdict(set)       # test -> {(kind, file, line, col, cls, chain, from_header)}
attr = defaultdict(set)     # test -> {(ns, name, family, file, line, col, cls, has_entry)}
A_row = defaultdict(set)
entry_no_event = Counter(); entry_total = 0; runs = 0; modes = Counter()
for f in sorted(logs.rglob("ev-*")):
    lines = f.read_text(errors="replace").splitlines()
    if not lines:
        continue
    runs += 1
    head = lines[0].split("\t")
    test = rel(head[1]); modes[head[2]] += 1
    events = [l.split("\t") for l in lines[1:] if l.startswith("E\t")]
    entries = [l.split("\t") for l in lines[1:] if l.startswith("A\t")]
    ev_pos = {(e[7], e[8]) for e in events if e[1] == "3"}
    for a in entries:
        # A family ns name attrkind file line seq col oseq ocol sys cls
        fam, ns, name, where_file, line, seq, col = a[1], a[2], a[3], a[5], a[6], a[7], a[8]
        if ns == "cerastes" or seq == "0":
            continue
        entry_total += 1
        if (seq, col) not in ev_pos:
            entry_no_event[(fam, ns, name, a[4], rel(where_file), line, cls(where_file, a[12]), test)] += 1
    for e in events:
        # E kind family ns name file line seq col oseq ocol sys cls has_entry from_header chain defs
        kind, fam, ns, name = int(e[1]), e[2], e[3], e[4]
        path, line, col, c, has_entry, from_header, chain = e[5], e[6], e[8], cls(e[5], e[12]), e[13] == "1", e[14] == "1", e[15]
        if kind != 3:
            pp[test].add((KIND.get(kind, str(kind)), rel(path), int(line), int(col), c, chain, from_header))
            continue
        attr[test].add((ns, name, fam, rel(path), int(line), int(col), c, has_entry))
        s, n = bare(ns), bare(name)
        if c == "own" and not has_entry and not (s in ("", "gnu") and n in ALLOWED):
            A_row[test].add(((ns + "::" if ns else "") + name, int(line), int(col)))
print(f"{runs} logs ({dict(modes)}), {len(set(pp) | set(attr))} files with events")
print(f"== preprocessing events: {len(pp)} files")
by = Counter()
for t, s in pp.items():
    for k, path, line, col, c, chain, hdr in s:
        by[(k, c, chain, path if c != "own" else "(own)", line if c != "own" else 0, hdr)] += 1
for key, n in sorted(by.items(), key=str):
    print("  ", n, key)
print("== row P files:", len(pp))
for t in sorted(pp):
    s = sorted(pp[t], key=str)
    print("  ", t, "|", "; ".join(f"{k} {p}:{ln}:{col} [{c}] chain={ch}{' (cerastes.h)' if h else ''}" for k, p, ln, col, c, ch, h in s[:4]),
          f"(+{len(s) - 4})" if len(s) > 4 else "")
pc = sorted(t for t, s in pp.items() if any(x[6] for x in s))
print("== row Pc files (chain holds a macro of <cerastes.h>):", len(pc))
for t in pc:
    print("  ", t, "|", "; ".join(sorted(f"{k} {p}:{ln} chain={ch}" for k, p, ln, col, c, ch, h in pp[t] if h)))
print("== attribute events by (class, syntax family, ns::name, has IL entry): events, files")
c2 = defaultdict(lambda: [0, set()])
for t, s in attr.items():
    for ns, name, fam, path, line, col, c, has in s:
        v = c2[(c, fam, (ns + "::" if ns else "") + name, has)]; v[0] += 1; v[1].add(t)
for key, (n, ts) in sorted(c2.items(), key=str):
    print("  ", key, n, len(ts))
print(f"== IL entries (not cerastes's, placed): {entry_total}; with no event at their position: {sum(entry_no_event.values())}")
agg = Counter()
for (fam, ns, name, kind, path, line, c, test), n in entry_no_event.items():
    agg[(fam, ns, name, kind, c, path, line)] += n
for key, n in sorted(agg.items(), key=str)[:80]:
    print("  ", n, key)
print(f"== row A files: {len(A_row)}")
for t in sorted(A_row):
    print("  ", t, "|", sorted(A_row[t]))
