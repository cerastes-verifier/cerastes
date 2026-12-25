# every unit (line or block) between `w_p := v` and the test: dropped, moved to every other place of the region and right behind the test; accepted by c4?
import sys, pathlib, time
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import h
L4 = h.load("c4")
sys.path.insert(0, str(h.A/"c4/scripts"))
import lint_mutate as lm
for x in sys.argv[1:]:
    p = pathlib.Path(x); ls = p.read_text().split("\n"); mp = pathlib.Path(x+".map").read_text()
    assert not h.lint(L4, "\n".join(ls), mp)
    a = next(i for i, l in enumerate(ls) if l.strip().startswith("w_p_0 := v_"))
    b = next(i for i in range(a, len(ls)) if ls[i].strip().startswith("goto l_brk")) - 1
    ind = len(ls[a]) - len(ls[a].lstrip())
    units = []; i = a+1
    while i < b:
        j = i
        if ls[i].rstrip().endswith("{"):
            while not (ls[j].strip() == "}" and len(ls[j]) - len(ls[j].lstrip()) == ind): j += 1
        units.append((i+1, j+1)); i = j+1
    print(p.name, "region", a+1, b+1, "units", len(units))
    places = [u[0]-1 for u in units] + [b, b+3]   # after these lines: before each unit, before the test, right behind its block
    n = 0; t0 = time.time(); drop = []; mv = []
    for u in units:
        rng = range(u[0], u[1]+1)
        m = lm.Mutant("x", u[0], "drop", drops=set(rng)); mt, mm = lm.apply(ls, mp, m); n += 1
        r = h.lint(L4, mt, mm)
        if not r: drop.append(u)
        for q in places:
            if q in (u[0]-1, u[1]) or (len(rng) == 1 and q >= units[2][0] - 1 and q <= b): continue
            m = lm.Mutant("x", u[0], "move", drops=set(rng), inserts=[(q, ls[k-1], k) for k in rng], carry=True)
            mt, mm = lm.apply(ls, mp, m); n += 1
            if not h.lint(L4, mt, mm): mv.append((u, q))
    print(n, "mutants", round(time.time()-t0), "s")
    for u in drop: print("  DROP accepted", u, ls[u[0]-1].strip()[:170])
    for u, q in mv: print("  MOVE accepted", u, "after", q, ls[u[0]-1].strip()[:130])
