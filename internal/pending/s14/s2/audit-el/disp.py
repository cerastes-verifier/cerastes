import sys, pathlib, re
sys.dont_write_bytecode = True
which = sys.argv[1]
S = pathlib.Path(sys.argv[2]); A = S/"audit-el"
sys.path.insert(0, str(S/("chk-ce" if which == "new" else "f3-wt")/"scripts"))
import lint_viper as lv
print(which, lv.__file__.replace(str(S), "S"))
d = A/("v4" if which == "new" else "vb")
def load(p): return p.read_text(), pathlib.Path(str(p)+".map").read_text()
def permute(t, m, order):
    L = t.split("\n"); pos = {o: k for k, o in enumerate(order, 1)}
    rows = [r.split("\t") for r in m.split("\n") if r.strip()]
    for r in rows: r[0] = str(pos[int(r[0])])
    rows.sort(key=lambda r: int(r[0]))
    return "\n".join(L[o-1] for o in order), "\n".join("\t".join(r) for r in rows) + "\n"
def show(tag, t, m):
    p = lv.lint_vpr(t, m, "t.vpr", "t.vpr.map"); print("CLEAN" if not p else "refused", tag, [x[:260] for x in p[:4]], len(p))
if which == "old":
    for f in ("l06_literal_param", "l22_literal_static"):
        show(f, *load(d/(f + ".vpr")))
t, m = load(d/"w1.c.vpr"); L = t.split("\n"); full = list(range(1, len(L)+1))
show("w1 as written", t, m)
c = next(i for i, l in enumerate(L, 1) if l == "  t__1 := f_gone__2(v_h__0)")
le = next(i for i in range(c, len(L)) if L[i-1] == "  label l_end")
for tag, at in (("call before the snapshot", next(i for i in range(c, le) if L[i-1].startswith("  exm_L0__0 := "))-1), ("call behind the token row", next(i for i in range(c, le) if ".tok) != write) || (!" in L[i-1]))):
    o = [n for n in full if n != c]; o.insert(o.index(at)+1, c)
    t2, m2 = permute(t, m, o); show(tag, t2, m2)
    if which == "new": (A/"sil").mkdir(exist_ok=True); n = tag.replace(" ", "_"); (A/"sil"/(n+".vpr")).write_text(t2); (A/"sil"/(n+".vpr.map")).write_text(m2)
