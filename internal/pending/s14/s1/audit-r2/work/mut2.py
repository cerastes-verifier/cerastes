# drop the step and `w_c := v` (and the fold on demand before them) at each jump out of a walk's loop; the map follows
import sys, pathlib, re, json
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import h
L4 = h.load("c4")
sys.path.insert(0, str(h.A/"c4/scripts"))
import lint_mutate as lm
OUT = h.A/"mut"; OUT.mkdir(exist_ok=True)
todo = []
for x in sys.argv[1:]:
    p = pathlib.Path(x)
    ls = p.read_text().split("\n"); mp = pathlib.Path(x+".map").read_text()
    for i, l in enumerate(ls):
        if l.strip().startswith("goto l_brk") and ls[i-1].strip().startswith("w_c_"):
            g = i
            # back over w_c and the step block
            j = g-2; ind = len(ls[j]) - len(ls[j].lstrip())
            while not (ls[j].strip().startswith("if (") and len(ls[j]) - len(ls[j].lstrip()) == ind): j -= 1
            top = j
            # all lines from the opening `if` of the block of the goto
            k = j-1
            while len(ls[k]) - len(ls[k].lstrip()) >= ind: k -= 1
            for name, lo in (("step", top), ("all", k+1)):
                m = lm.Mutant("x", lo+1, f"{name} dropped at the break of line {g+1}", drops=set(range(lo+1, g+1)))
                mt, mm = lm.apply(ls, mp, m)
                r4 = h.lint(L4, mt, mm)
                todo.append((p.name, name, g+1, ls[k].strip()[:60], mt, mm, r4))
L1 = h.load("c1")
for n, name, g, head, mt, mm, r4 in todo:
    r1 = h.lint(L1, mt, mm)
    print(f"{n:20} {name:5} goto@{g} head=`{head}` c4={'ACCEPTED' if not r4 else 'refused'} c1={'ACCEPTED' if not r1 else 'refused'}")
    if r4: print("      ", r4[0][:200])
    if not r4:
        f = OUT/f"{n[:-4]}.{name}{g}.vpr"; f.write_text(mt); pathlib.Path(str(f)+".map").write_text(mm)
