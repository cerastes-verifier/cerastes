import sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).parent)); import h
L = h.load("c4"); sys.path.insert(0, str(h.A/"c4/scripts")); import lint_mutate as lm
for x in sys.argv[1:]:
    ls = pathlib.Path(x).read_text().split("\n"); mp = pathlib.Path(x+".map").read_text()
    g = next(i for i, l in enumerate(ls) if l.strip().startswith("goto l_brk")) + 1
    print(ls[g-2].strip()[:80], "| base:", len(h.lint(L, "\n".join(ls), mp)))
    mt, mm = lm.apply(ls, mp, lm.Mutant("x", g, "test dropped", drops={g-1, g, g+1}))
    r = h.lint(L, mt, mm); print("test dropped: c4", "ACCEPTED" if not r else r[0][:200])
    f = h.A/"mut"/("nt_"+pathlib.Path(x).name); f.write_text(mt); pathlib.Path(str(f)+".map").write_text(mm)
