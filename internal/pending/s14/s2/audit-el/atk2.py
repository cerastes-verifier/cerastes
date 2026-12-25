from h import *
F = S/"chk-ce/scripts/testdata/return_unfold"
t, m = load(F/"list.vpr"); L = t.split("\n"); full = list(range(1, len(L)+1))
g1, g2 = [i for i, l in enumerate(L, 1) if re.match(r"  if \(\(\(p_h__0 != null\) && \(perm", l)]
le = [i for i, l in enumerate(L, 1) if l.strip() == "label l_end"][-1]
assert le > g2
def moveln(ls, to_after, tag, keep=False):
    o = []
    for n in full:
        if n in ls and not keep: continue
        o.append(n)
        if n == to_after: o += ls
    tt, mp = permute(t, m, o); show(tag, tt, mp)
moveln([le+1], g2-1, "tok leak row before the landing's run"); moveln([le+1, le+2], g2-1, "both leak rows before landing's run")
moveln([le+1, le+2], g1-1, "both leak rows before first run"); moveln([le+2], g2-1, "PL leak row before landing's run")
def ins(after, new, tag, extra=None):
    o = []
    for n in full:
        o.append(n)
        if n == after: o += new
    tt, mp = permute(t, m, o)
    if extra: mp = "\n".join(sorted([r for r in mp.split("\n") if r.strip()] + extra(after+1), key=lambda r: int(r.split("\t")[0]))) + "\n"
    show(tag, tt, mp)
rowof = lambda n: next(r for r in m.split("\n") if r.startswith(f"{n}\t")).split("\t", 1)[1]
ins(g1-1, [L[le]], "COPY of tok leak row (with map) before run", lambda n: [f"{n}\t{rowof(le+1)}"])
ins(g1-1, [L[le+1]], "COPY of PL leak row (with map) before run", lambda n: [f"{n}\t{rowof(le+2)}"])
# a `label l_end`/goto trick: run + rows moved so that the run is before call
# what the same comment / CR does on a line that is not taken
def rep(line, new, tag):
    LL = L[:]; LL[line-1] = new; show(tag, "\n".join(LL), m)
rep(g1+3, L[g1+2] + "\r", "CR on the first row (control)")
rep(g1+3, L[g1+2] + " // cerastes:inhale-ok x", "inhale-ok on the first row (control)")
rep(g1+3, L[g1+2] + " // note", "note on first row (control)")
rep(g1+1, L[g1] + " // cerastes:struct-types p_h__0=struct_9_x", "witness comment on unfold")
rep(g1+4, L[g1+3] + " // cerastes:struct-types p_h__0=struct_9_x", "witness comment on second row (control)")
rep(g1+1, L[g1] + " /* x */", "block comment on unfold")
rep(g1+1, "    unfold acc(PL_node__0(p_h__0), write) /*/ */", "/*/ comment on unfold")
rep(g1+1, "    unfold /* a */ acc(PL_node__0(p_h__0), write)", "inner comment on unfold")
rep(g1+4, L[g1+3] + " /*/ */", "/*/ comment on second row (control)")
rep(g1, L[g1-1].replace("  if (", "  if (/*{*/"), "/*{*/ in the guard")
rep(g1, "  \u00a0" + L[g1-1].strip(), "nbsp before if")
rep(g1, "\x0b" + L[g1-1], "vertical tab before if")
rep(g1, "\x0c" + L[g1-1], "form feed before if")
rep(g1, "\x85" + L[g1-1], "NEL before if")
rep(g1+4, "\x0b" + L[g1+3], "vertical tab before second row (control)")
rep(g1+4, "\u00a0" + L[g1+3], "nbsp before second row (control)")
rep(g1+4, "\x85" + L[g1+3], "NEL before second row (control)")
# message line numbers: a defect after the runs in each rule: numbers right?
LL = L[:]; LL[le] = "  assert true"; p = lint("\n".join(LL), m); print("leak row line is", le+1, [x[:150] for x in p[:3]])
rows = m.split("\n")
bad = "\n".join(rows + [f"{le+1}\tfoo.bar\tinternal\tlist.c\t1\t1\tx"]); p = lint(t, bad); print("malformed last row, map line", len(rows)+1, [x[:200] for x in p[:3]])
bad = "\n".join(r for r in rows if not r.startswith(f"{g2+3}\t")); p = lint(t, bad); print("row missing on", g2+3, [x[:200] for x in p[:3]])
# messages that name another line in their text
import itertools
LL = L[:]; LL[g2+10] = LL[g2+10].replace("write", "none"); p = lint("\n".join(LL), m); print("altered line", g2+11, [x[:260] for x in p[:3]])
