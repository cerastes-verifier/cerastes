#!/usr/bin/env python3
"""LW item 5: the mechanical split of the CLEAN witness mutants (lint_mutate --out tsv) and a verdict for each candidate from the two-edit battery (twoedit.py's tsv).
A CANDIDATE: a clean mutant of a method other than program_start whose affected root r has a line in that method (requires, ensures or body) that states a count DIRECTLY on member(r, k):
`len(member(r, k)) == N` or a quantified row over `loc(member(r, k), j)` bounded `(j < N)`, N > 1, the line loading no pointer (`.v_ptr_` or `hv_`).
usage: split.py <witness tsv> <twoedit tsv>"""
import re, sys, os, collections
muts = [l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if l.startswith("CLEAN\twitness-")]
te = collections.defaultdict(list)
for l in open(sys.argv[2]):
    f = l.rstrip("\n").split("\t")
    if len(f) < 8: continue
    m = re.match(r"([^ ]+) \[([^\]]*)\]", f[2])
    if m: te[(os.path.basename(f[0]), m.group(1), m.group(2))].append(f)
W = re.compile(r"cerastes:struct-types (.*)$")
cache = {}
stats = collections.Counter(); out = []
for _c, cls, path, line, desc, _b in muts:
    if cls not in ("witness-entry-renamed", "witness-type-bogus", "witness-entry-dropped", "witness-comment-dropped"): continue
    if path not in cache: cache[path] = open(path).read().split("\n")
    lines = cache[path]; i = int(line) - 1; head = lines[i]
    meth = head.split("(")[0].split()[1]
    if meth == "program_start":
        stats[(cls, "program_start: excluded")] += 1; continue
    if cls == "witness-comment-dropped":
        roots = [e.partition("=")[0] for e in W.search(head).group(1).split()]
    else:
        roots = [re.search(r"`([^`]+)`", desc).group(1)]
    end = next((j for j in range(i + 1, len(lines)) if lines[j].startswith("method ")), len(lines))
    hit = []
    for r in roots:
        for j in range(i + 1, end):
            s = lines[j]
            if ".v_ptr_" in s or re.search(r"(?<![\w$'])hv_", s): continue
            for m in re.finditer(rf"len\(member\({re.escape(r)}, (\d+)\)\) == (\d+)", s):
                if int(m.group(2)) > 1: hit.append((r, j + 1, m.group(0)))
            if re.search(rf"loc\(member\({re.escape(r)}, \d+\), [a-z]\)", s):
                for m in re.finditer(r"\(([a-z]) < (\d+)\)", s):
                    if int(m.group(2)) > 1: hit.append((r, j + 1, f"bound {m.group(0)}"))
    if not hit:
        stats[(cls, "no direct count")] += 1; continue
    stats[(cls, "CANDIDATE")] += 1
    rs = sorted({h[0] for h in hit})
    v = []
    for r in rs:
        rows = te.get((os.path.basename(path), meth, r), [])
        holes = [x for x in rows if x[4] == "M1refused" and x[5] == "M2clean"]
        c = collections.Counter((x[4], x[5]) for x in rows)
        v.append(f"{r}: te={len(rows)} holes={len(holes)} {dict(c)}")
    out.append((cls, os.path.basename(path), meth, desc[:60], hit[0], " | ".join(v)))
for k, n in sorted(stats.items()): print(n, k)
verd = collections.Counter()
for o in out:
    key = "HOLE" if "holes=0" not in o[5] or any(f"holes={n}" in o[5] for n in range(1, 999)) else ("no-te-rows" if "te=0" in o[5] else "no hole")
    verd[key] += 1
print(dict(verd))
for o in out: print("\t".join(map(str, o)))
