#!/usr/bin/env python3
"""LW item 5 check: join every candidate (file, method, root) of split_*.out with the two-edit rows of all te_*.tsv; print the candidates with no row (not determined) and counts.
Also item 6 (c): from-0 rows over a bound local whose root is a copy of a witnessed formal that are NOT `acc` rows."""
import os, re, collections, glob
te = collections.defaultdict(list)
for t in glob.glob("build/audit-LW/te_*.tsv"):
    for l in open(t):
        f = l.rstrip("\n").split("\t")
        if len(f) < 6: continue
        desc = f[2] if f[2].startswith(("f_", "pf_", "program_start")) else f[3]
        m = re.match(r"([^ ]+) \[([^\]]*)\]", desc)
        if m: te[(os.path.basename(os.path.realpath(f[0])), m.group(1), m.group(2))].append(f)
for so, d in (("build/audit-LW/split_vir.out", "build/audit-LW/wvir"), ("build/audit-LW/split_regen.out", "build/audit-LW/wregen")):
    trip = set()
    for l in open(so):
        f = l.rstrip("\n").split("\t")
        if len(f) == 6 and f[0].startswith("witness-"):
            for part in f[5].split(" | "):
                trip.add((os.path.basename(os.path.realpath(os.path.join(d, f[1]))), f[2], part.split(":")[0]))
    none = [t for t in trip if not te.get(t)]
    holes = [t for t in trip if any(x[4 if len(x) > 7 else 4] == "M1refused" and x[5] == "M2clean" for x in te.get(t, []))]
    print(so, "candidate roots", len(trip), "with two-edit rows", len(trip) - len(none), "without (not determined)", len(none), "holes", len(holes))
    for t in sorted(none)[:20]: print("   ND", t)
B = re.compile(r"^\s+([A-Za-z_][\w$']*) := (.*)$")
n = 0; ex = []
for root in ("build/audit-LW/regen", "build/audit-LW/vir"):
    for dd, _ds, fs in os.walk(root):
        for fn in fs:
            if not fn.endswith(".vpr"): continue
            lines = open(os.path.join(dd, fn)).read().split("\n"); w = {}; asg = {}
            for i, l in enumerate(lines):
                if l.startswith("method "):
                    m = re.search(r"cerastes:struct-types (.*)$", l); w = dict(e.split("=") for e in m.group(1).split()) if m else {}; asg = {}; continue
                if (m := B.match(l)): asg.setdefault(m.group(1), []).append(m.group(2).strip()); continue
                s = l.strip()
                if not re.match(r"(assert|invariant|exhale|inhale) forall", s) or not re.search(r"\(0 <= k\) && \(k < \d+\)", s): continue
                for t, rh in asg.items():
                    if f"block_of({t})" not in s or len(rh) != 1: continue
                    mm = re.match(r"loc\(member\(([A-Za-z_][\w$']*), \d+\), 0\)$", rh[0])
                    if not mm: continue
                    r = mm.group(1); src = asg.get(r, [None])
                    root_ok = r in w or (len(src) == 1 and src[0] in w)
                    if root_ok and "==> acc(" not in s:
                        n += 1
                        if len(ex) < 3: ex.append((fn, i + 1, s[:160]))
print("from-0 non-acc rows over a bound local of a witnessed formal or its copy:", n, ex)
