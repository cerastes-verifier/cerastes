"""my own mutants against the final lint (per-file rules; accepted ones are written to ../acc for the token check)"""
import sys, re, pathlib, importlib.util
R = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/audit-r1")
sys.path.insert(0, str(R / "k3/scripts")); sys.dont_write_bytecode = True
import lint_viper as L
D = R / "k3/scripts/testdata/part_k"
G = R / "regen/tests/memory"
class F:
    def __init__(s, p):
        s.name = p.name; txt = p.read_text().split("\n"); ent = {}; s.head = []
        for l in p.with_name(p.name + ".map").read_text().split("\n"):
            f = l.split("\t")
            if not l: continue
            if f[0].isdigit(): ent.setdefault(int(f[0]), []).append(f[1:])
            else: s.head.append(l)
        s.r = [(t, ent.get(i + 1, [])) for i, t in enumerate(txt)]
    def ix(s, pat, nth=0, after=0):
        hits = [i for i, (t, _e) in enumerate(s.r) if i >= after and re.search(pat, t)]
        return hits[nth]
    def end(s, i):   # the closing brace of the block opened on row i
        ind = re.match(r" *", s.r[i][0]).group(0)
        return next(j for j in range(i + 1, len(s.r)) if s.r[j][0].startswith(ind + "}"))
def render(rows, head):
    m = list(head)
    for i, (_t, e) in enumerate(rows, 1): m += ["\t".join([str(i)] + x) for x in e]
    return "\n".join(t for t, _ in rows), "\n".join(m) + "\n"
acc = R / "acc"; acc.mkdir(exist_ok=True)
res = []
def try_(label, f, rows):
    t, m = render(rows, f.head)
    p = L.lint_vpr(t, m, "x")
    ok = not p
    print(("ACCEPTED " if ok else "refused  ") + label + ("" if ok else f"  [{len(p)}] " + p[0][:230]))
    if ok:
        n = re.sub(r"\W+", "_", label); (acc / (n + ".vpr")).write_text(t); (acc / (n + ".vpr.map")).write_text(m)
    res.append((label, ok))
def move(rows, a, b, to):   # rows[a..b] to stand before row `to` (index in the old list)
    blk = rows[a:b + 1]
    if to > b: return rows[:a] + rows[b + 1:to] + blk + rows[to:]
    return rows[:to] + blk + rows[to:a] + rows[b + 1:]
def ins(rows, at, new): return rows[:at] + new + rows[at:]
GB = r"^ *if \(w_r_0 && "
