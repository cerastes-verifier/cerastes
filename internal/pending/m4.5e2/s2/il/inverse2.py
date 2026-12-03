#!/usr/bin/env python3
# X1's exact inverse rule (plan section 3 item 8): remove the rows of Part X from a new self-test output, renumber, and the file must equal the baseline's, byte for byte.
import os, re, sys
base, new = sys.argv[1], sys.argv[2]
PHRASE = ", which may point outside the structures this function holds"
names = sorted(f[:-4] for f in os.listdir(base) if f.endswith(".vpr"))
newnames = set(f[:-4] for f in os.listdir(new) if f.endswith(".vpr"))
extra_removed = []; changed = 0; fail = []; bind_cases = 0; bind_lines = 0; rows_total = 0; only_old = [n for n in names if n not in newnames]
unchanged = 0; per = {}
for n in names:
    if n not in newnames: continue
    bv = open(f"{base}/{n}.vpr", "rb").read(); bm = open(f"{base}/{n}.vpr.map", "rb").read()
    nv = open(f"{new}/{n}.vpr", "rb").read(); nm = open(f"{new}/{n}.vpr.map", "rb").read()
    if bv == nv and bm == nm:
        unchanged += 1; continue
    changed += 1
    mlines = nm.decode().split("\n")
    removed = []
    vl0 = nv.decode().split("\n")
    nb = 0
    for i0, l0 in enumerate(vl0, 1):
        if re.match(r"^\s*(var )?b__[0-9]+( := |: Ref$)", l0):
            nb += 1
            extra_removed.append(i0)
    for l in mlines:
        f = l.split("\t")
        if len(f) >= 7 and f[2] == "permission" and f[-1].endswith(PHRASE):
            removed.append(int(f[0]))
    rowlines = list(removed)
    removed += extra_removed; extra_removed.clear()
    if nb: bind_cases += 1; bind_lines += nb
    removed.sort()
    if not rowlines:
        fail.append((n, "changed with no Part X row")); continue
    rows_total += len(rowlines); per[n] = len(rowlines)
    rs = set(removed)
    vl = nv.decode().split("\n")
    ok = True
    for r in removed:
        if not vl[r-1].lstrip().startswith(("assert ", "b__", "var b__")): ok = False
    if not ok: fail.append((n, "removed line is not an assert")); continue
    def shift(x): return x - sum(1 for r in removed if r < x)
    out = []
    for i, l in enumerate(vl, 1):
        if i in rs: continue
        m = re.match(r"^(// expect: error \S+ @ L)(\d+)$", l)
        if m:
            nn = int(m.group(2))
            if nn in rs: fail.append((n, "an expectation names the row")); ok = False; break
            l = m.group(1) + str(shift(nn))
        out.append(l)
    if not ok: continue
    ov = "\n".join(out).encode()
    om = []
    for l in mlines:
        f = l.split("\t")
        if len(f) >= 7 and f[0].isdigit():
            if int(f[0]) in rs: continue
            f[0] = str(shift(int(f[0])))
            l = "\t".join(f)
        om.append(l)
    om = "\n".join(om).encode()
    if ov != bv: fail.append((n, "vpr differs after the inverse"))
    if om != bm: fail.append((n, "map differs after the inverse"))
print("binding lines", bind_lines, "in cases", bind_cases)
print("base cases", len(names), "unchanged", unchanged, "changed", changed, "rows removed", rows_total, "only in base", len(only_old), "failures", len(fail))
for f in fail[:30]: print("FAIL", f)
import json; json.dump(per, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "changed-rows.json"), "w"), indent=0)
