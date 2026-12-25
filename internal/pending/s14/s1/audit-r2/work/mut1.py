# lint_mutate's kept classes over the probes: which mutants does c4 accept, and does c1 refuse them?
import sys, pathlib, time
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import h
L4 = h.load("c4")
sys.path.insert(0, str(h.A/"c4/scripts"))
import lint_mutate as lm
fs = [pathlib.Path(x) for x in sys.argv[1:]]
acc = []
t0 = time.time(); n = 0
for p in fs:
    lines = p.read_text().split("\n"); mp = pathlib.Path(str(p)+".map").read_text()
    if h.lint(L4, "\n".join(lines), mp): print("skip (base refused)", p.name); continue
    for m in lm.generate(lines, frozenset(lm.KEPT_CLASSES), "contracts", mp):
        mt, mm = lm.apply(lines, mp, m); n += 1
        if not h.lint(L4, mt, mm): acc.append((p.name, m, mt, mm))
print(n, "mutants", round(time.time()-t0), "s; accepted by c4:", len(acc))
L1 = h.load("c1")
for name, m, mt, mm in acc:
    r = h.lint(L1, mt, mm)
    print(name, m.cls if hasattr(m,'cls') else m, m.line, m.desc, "| c1:", "accepted" if not r else "REFUSED " + r[0][:150])
