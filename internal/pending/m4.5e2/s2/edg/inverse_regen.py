#!/usr/bin/env python3
"""Flips X: the EXACT inverse rule over two kept-Viper trees (regen layout: <test>.<mode>.vpr and .vpr.map).

usage: inverse_regen.py <base dir> <new dir> <out prefix>

For every entry whose files differ: take the new map's rows of Part X (category permission, message
"passes `x`|a pointer, which may point outside the structures this function holds" or "returns ...");
the binding lines (`var b__N: Ref`, `b__N := ...`; the baseline has no `b__` name anywhere); remove the
row lines and the binding lines from the .vpr, the row entries from the .map, renumber every other map
line by the number of removed lines before it, and compare byte for byte with the baseline's files.
A file that does not reduce, an entry only in one tree, a removed line that is not what the rule names,
a map entry (not a row) on a removed line: FAIL.  Writes <out prefix>-actual.txt (changed test paths,
mode suffix dropped, sorted) and <out prefix>-stats.json.
"""
import json
import os
import re
import sys
from collections import Counter

base, new, outp = sys.argv[1:4]
PHRASE = ", which may point outside the structures this function holds"
BIND_DECL = re.compile(r"^\s*var b__[0-9]+: Ref$")
BIND_ASSIGN = re.compile(r"^\s*b__[0-9]+ := ")


def entries(root):
    out = set()
    for d, _, fs in os.walk(root):
        for f in fs:
            if f.endswith(".vpr"):
                out.add(os.path.relpath(os.path.join(d, f), root)[:-4])
    return out


eb, en = entries(base), entries(new)
fails = []
for e in sorted(eb - en):
    fails.append((e, "only in base"))
for e in sorted(en - eb):
    fails.append((e, "only in new"))
stats = Counter()
kind_rows = Counter()
per_file_rows = {}
changed_tests = set()
unchanged = 0
changed = 0
bind_files = []
for e in sorted(eb & en):
    bv = open(f"{base}/{e}.vpr", "rb").read()
    bm = open(f"{base}/{e}.vpr.map", "rb").read()
    nv = open(f"{new}/{e}.vpr", "rb").read()
    nm = open(f"{new}/{e}.vpr.map", "rb").read()
    if bv == nv and bm == nm:
        unchanged += 1
        continue
    changed += 1
    test = re.sub(r"\.(c23|c\+\+20)$", "", e)
    changed_tests.add(test)
    mlines = nm.decode().split("\n")
    vl = nv.decode().split("\n")
    rows = []
    kinds = []
    for l in mlines:
        f = l.split("\t")
        if len(f) >= 7 and f[0].isdigit() and f[2] == "permission" and f[6].endswith(PHRASE):
            rows.append(int(f[0]))
            kinds.append(re.sub(r"`[^`]*`", "X", f[6]).split(",")[0])
    if not rows:
        fails.append((e, "changed with no Part X row"))
        continue
    if len(set(rows)) != len(rows):
        fails.append((e, "two rows on one line"))
        continue
    ok = True
    for r in rows:
        if not vl[r - 1].lstrip().startswith("assert "):
            fails.append((e, f"row line {r} is not an assert"))
            ok = False
            break
    if not ok:
        continue
    binds = [i for i, l in enumerate(vl, 1) if BIND_DECL.match(l) or BIND_ASSIGN.match(l)]
    nb_assign = sum(1 for i in binds if BIND_ASSIGN.match(vl[i - 1]))
    nb_decl = len(binds) - nb_assign
    if nb_assign != nb_decl:
        fails.append((e, f"binding declarations {nb_decl} vs assignments {nb_assign}"))
        continue
    removed = sorted(set(rows) | set(binds))
    rs = set(removed)
    rowset = set(rows)

    def shift(x):
        return x - sum(1 for r in removed if r < x)

    out_v = []
    bad = False
    for i, l in enumerate(vl, 1):
        if i in rs:
            continue
        m = re.match(r"^(// expect: error \S+ @ L)(\d+)$", l)
        if m:
            nn = int(m.group(2))
            if nn in rs:
                fails.append((e, "an expectation names a removed line"))
                bad = True
                break
            l = m.group(1) + str(shift(nn))
        out_v.append(l)
    if bad:
        continue
    om = []
    bad = False
    for l in mlines:
        f = l.split("\t")
        if len(f) >= 7 and f[0].isdigit():
            n = int(f[0])
            if n in rowset and f[2] == "permission" and f[6].endswith(PHRASE):
                continue
            if n in rs:
                fails.append((e, f"a map entry (not a row) on removed line {n}"))
                bad = True
                break
            f[0] = str(shift(n))
            l = "\t".join(f)
        om.append(l)
    if bad:
        continue
    ov = "\n".join(out_v).encode()
    omb = "\n".join(om).encode()
    if ov != bv:
        fails.append((e, "vpr differs after the inverse"))
    if omb != bm:
        fails.append((e, "map differs after the inverse"))
    stats["rows"] += len(rows)
    stats["bindings"] += nb_assign
    for k in kinds:
        kind_rows[k] += 1
    if nb_assign:
        bind_files.append((e, nb_assign))
    per_file_rows[e] = len(rows)

res = {
    "base_entries": len(eb),
    "new_entries": len(en),
    "unchanged": unchanged,
    "changed": changed,
    "rows": stats["rows"],
    "bindings": stats["bindings"],
    "kinds": dict(kind_rows),
    "binding_files": bind_files,
    "failures": len(fails),
    "changed_tests": len(changed_tests),
}
print(json.dumps(res, indent=1))
for f in fails[:60]:
    print("FAIL", f)
json.dump(res, open(outp + "-stats.json", "w"), indent=1)
json.dump(per_file_rows, open(outp + "-rows-per-entry.json", "w"), indent=0)
open(outp + "-actual.txt", "w").write("\n".join(sorted(changed_tests)) + "\n")
