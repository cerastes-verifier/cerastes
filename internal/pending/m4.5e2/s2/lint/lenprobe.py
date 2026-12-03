import sys, re, os, importlib.util, collections
sys.path.insert(0, "scripts")
import lint_viper as lv
corpus = sys.argv[1]; names = open(sys.argv[2]).read().split()
seen = collections.Counter(); ex = {}
for n in names:
    t = open(f"{corpus}/{n}.vpr").read(); mp = open(f"{corpus}/{n}.vpr.map").read()
    lines = t.split("\n")
    rows = [int(l.split("\t")[0]) for l in mp.split("\n") if l and ", which may point outside the structures" in l]
    base = lv.lint_vpr(t, mp, "x", "x.map")
    for r in rows:
        L = lines[r-1]
        if "forall" in L: continue
        m = re.search(r"len\(member\((\w+), 0\)\) == 1\)", L)
        if not m: continue
        L2 = L.replace(m.group(0), m.group(0).replace("== 1", "== 9"), 1)
        pr = lv.lint_vpr("\n".join(lines[:r-1] + [L2] + lines[r:]), mp, "x", "x.map")
        if len(pr) > len(base):
            k = pr[-1][:160]; seen[k[k.index(":", 6):][:150]] += 1; ex.setdefault(k[k.index(":", 6):][:150], (n, r))
for k, c in seen.most_common(): print(c, k, ex[k])
