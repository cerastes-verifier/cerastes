import sys, pathlib, time
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import h, re
L4, L1 = h.load("c4"), None
fs = [pathlib.Path(x) for x in sys.argv[1:]]
res4 = {}
for p in fs:
    t = p.read_text(); m = pathlib.Path(str(p)+".map").read_text()
    res4[p] = h.lint(L4, t, m)
L1 = h.load("c1")
for p in fs:
    t = p.read_text(); m = pathlib.Path(str(p)+".map").read_text()
    r1 = h.lint(L1, t, m)
    r4 = res4[p]
    ls = t.split("\n")
    walk = any("--*" in l for l in ls)
    test = [l.strip()[:90] for i, l in enumerate(ls) if i+1 < len(ls) and ls[i+1].strip().startswith("goto l_brk")]
    print(f"{p.name:24} walk={walk} c4={len(r4)} c1={len(r1)} tests={test}")
    for x in r4[:3]: print("     c4:", x[:330])
    if r1 != r4:
        for x in r1[:3]: print("     c1:", x[:330])
