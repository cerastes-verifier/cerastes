import sys, re, importlib.util, pathlib
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/chk-ce/scripts")
sys.dont_write_bytecode = True
import lint_viper as lv
S = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2"); A = S/"audit-el"
def load(p):
    p = pathlib.Path(p)
    return p.read_text(), pathlib.Path(str(p)+".map").read_text()
def lint(t, m):
    return lv.lint_vpr(t, m, "t.vpr", "t.vpr.map")
def shift(m, pairs):
    """map rows renumbered by fn"""
    out = []
    for raw in m.split("\n"):
        f = raw.split("\t")
        if len(f) >= 7:
            n = pairs(int(f[0]))
            if n is None: continue
            f[0] = str(n); raw = "\t".join(f)
        out.append(raw)
    # keep sorted by line
    body = [r for r in out if r.strip()]
    body.sort(key=lambda r: int(r.split("\t")[0]))
    return "\n".join(body) + "\n"
def permute(t, m, order):
    """order: list of (old line number | str new line); the map follows"""
    L = t.split("\n")
    new, pos = [], {}
    for k, o in enumerate(order, 1):
        if isinstance(o, int):
            new.append(L[o-1]); pos.setdefault(o, k)
        else: new.append(o)
    return "\n".join(new), shift(m, lambda n: pos.get(n))
def show(tag, t, m):
    p = lint(t, m)
    print(("CLEAN   " if not p else "refused ") + tag + ("" if not p else "  :: " + p[0][:230] + (f"  (+{len(p)-1})" if len(p) > 1 else "")))
    return p
