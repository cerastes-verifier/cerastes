from h import *
F = S/"chk-ce/scripts/testdata/return_unfold"
t, m = load(F/"sites.vpr"); L = t.split("\n"); full = list(range(1, len(L)+1))
heads = [i for i, l in enumerate(L, 1) if re.match(r"  if \(\(\((p_\w+|res) != null\) && \(perm", l)]
print("runs", heads, [L[i][:60].strip() for i in heads])
show("sites unaltered", t, m)
a, b = heads[-2:]
assert b == a+3
A_, B_ = [a, a+1, a+2], [b, b+1, b+2]
def order(tag, blk, drop=(), at=None, extra_map=None, ins=None):
    o = []
    for n in full:
        if n == a: o += blk; continue
        if n in A_+B_ or n in drop: continue
        o.append(n)
        if ins and n == ins[0]: o += ins[1]
    tt, mp = permute(t, m, o); show(tag, tt, mp); return tt, mp
order("identity", A_+B_); order("swapped", B_+A_); order("first only", A_); order("second only", B_)
order("dup first", A_+A_+B_); order("dup second", A_+B_+B_); order("none", [])
order("other list's block after them", A_+B_, ins=(b+2, []))
i1 = [L[a-1], L[a], L[a+1]]
order("third block over v_b", A_+B_+[x.replace("p_a__1", "v_b__2") for x in i1])
order("third block over p_b (no site)", A_+B_+[x.replace("p_a__1", "p_b__2") for x in i1])
order("p_b instead of res", A_+[x.replace("p_a__1", "p_b__2") for x in i1])
order("statement between blocks", A_+["  assert true"]+B_)
order("blank between blocks", A_+[""]+B_)
order("nested", [a, a+1]+B_+[a+2])
# in a method without such a site (f_look): before its end rows
lk = next(i for i, l in enumerate(L, 1) if l.startswith("method f_look__") and "__wf" not in l)
le = next(i for i in range(lk, len(L)) if L[i-1].strip() == "label l_end")
row = next(i for i in range(lk, le) if L[i-1].lstrip().startswith("assert"))
for at, tag in ((row-1, "before its first row"), (le-1, "before its label")):
    o = []
    for n in full:
        o.append(n)
        if n == at: o += [x.replace("p_a__1", "p_t__0") for x in i1]
    tt, mp = permute(t, m, o)
    show("block in f_look " + tag, tt, mp)
# the ensures altered: the site of a dropped from it / a site added
mt = next(i for i, l in enumerate(L, 1) if l.startswith("method f_through"))
ens = [i for i in range(mt, mt+30) if L[i-1].startswith("  ensures")]
print("ensures", len(ens), [L[i-1][:150] for i in ens])
LL = L[:]
# witness changed
print(L[mt-1][-160:])
LL = L[:]; LL[mt-1] = LL[mt-1].replace("p_a__1=struct_0_pair", "p_a__1=struct_9_x"); show("witness of a renamed", "\n".join(LL), m)
LL = L[:]; LL[mt-1] = re.sub(r"p_a__1=\S+ ?", "", LL[mt-1]); show("witness of a dropped", "\n".join(LL), m)
for g in [lines for lines in [A_, B_]]:
    o = [n for n in full if n not in g]; LL2, mp = permute(t, m, o)
    LL2 = LL2.replace(L[mt-1], re.sub(r"(p_a__1|res)=\S+ ?", "", L[mt-1])); show("block and witness dropped together", LL2, mp)
# dead code: rows + run copied behind goto l_end
# message lines
import collections
