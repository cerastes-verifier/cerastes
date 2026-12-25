from h import *
F = S/"chk-ce/scripts/testdata/return_unfold"
t, m = load(F/"list.vpr"); L = t.split("\n"); full = list(range(1, len(L)+1))
g1, g2 = [i for i, l in enumerate(L, 1) if re.match(r"  if \(\(\(p_h__0 != null\) && \(perm", l)]
call = next(i for i, l in enumerate(L, 1) if "f_touch__1(v_h__0)" in l)
def add(tag, at, block, row=True):
    o = []
    for n in full:
        o.append(n)
        if n == at: o += block
    tt, mp = permute(t, m, o)
    if row:
        k = next(i for i, b in enumerate(block) if "unfold" in b) + 1
        base = next(r for r in m.split("\n") if r.startswith(f"{g1+1}\t")).split("\t", 1)[1]
        rs = [r for r in mp.split("\n") if r.strip()] + [f"{at+k}\t{base}"]
        rs.sort(key=lambda r: int(r.split("\t")[0])); mp = "\n".join(rs) + "\n"
    show(tag, tt, mp)
I, U, E = L[g1-1], L[g1], L[g1+1]
add("plain block after call", call, [I, U, E])
for name, u in {"two spaces": U.replace("unfold acc", "unfold  acc"), "no space before write": U.replace(", write", ",write"), "extra parens arg": U.replace("(p_h__0)", "((p_h__0))"), "extra parens write": U.replace("write", "(write)"),
                "space in name": U.replace("0(p", "0 (p"), "no acc": "    unfold PL_node__0(p_h__0)", "space after unfold acc": U.replace("acc(", "acc ("), "paren whole": "    unfold (acc(PL_node__0(p_h__0), write))"}.items():
    add("displaced, " + name, call, [I, u, E])
    LL = L[:]; LL[g1] = u; show("in the run, " + name, "\n".join(LL), m)
add("bare unfold of formal, no if", call, [U.strip().rjust(len(U)-2)])
add("written-looking unfold with instance row", call, ["  assert perm(PL_node__0(p_h__0)) >= write", "  " + U.strip()])
add("alias local: v over p", call, [I.replace("p_h__0", "v_h__0"), U.replace("p_h__0", "v_h__0"), E])
print("--- fold variants over the formal"); add("fold formal after call", call, ["  fold acc(PL_node__0(p_h__0), write) // unfold"], row=False)
