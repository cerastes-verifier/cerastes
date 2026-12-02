import sys, os, re, collections
sys.path.insert(0, "scripts")
import lint_viper as L
used = []
orig = L.range_atom_row_problem
cur = [None]
def wrap(kw, guard, q, perm_formals, bound=None):
    def b(x):
        r = bound(x) if bound else None
        if r is not None:
            used.append((cur[0], x, tuple(sorted(r[0])), r[1][:40]))
        return r
    return orig(kw, guard, q, perm_formals, b if bound else None)
L.range_atom_row_problem = wrap
stat = collections.Counter(); ex = {}
for root in sys.argv[1:]:
    for dp, dn, fn in os.walk(root):
        for f in sorted(fn):
            if not f.endswith(".vpr"): continue
            p = os.path.join(dp, f); cur[0] = p
            text = open(p).read()
            n0 = len(used)
            L.lint_vpr(text, None, "t.vpr", None)
            for (pp, x, cs, why) in set(used[n0:]):
                src = L.split_source(text)
                rhs = [L.norm_viper(m.group("rhs")) for l in src.code if (m := L.LOCAL_ASSIGN_RE.match(l)) and m.group("lhs").strip() == x]
                kind = "gb" if any(r.startswith("loc(GB_") for r in rhs) else "member" if any(r.startswith("loc(member(") for r in rhs) else "other"
                stat[(kind, len(cs), bool(why))] += 1; ex.setdefault((kind, len(cs), bool(why)), (p, x, rhs[:1]))
for k, v in sorted(stat.items(), key=str): print(k, v, ex[k])
