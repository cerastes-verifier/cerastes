from h import *
t, m = load(A/"v3/k03_void_after_call.c.vpr"); L = t.split("\n"); full = list(range(1, len(L)+1))
show("unaltered", t, m)
g = [i for i, l in enumerate(L, 1) if re.match(r"  if \(\(\(p_h__0 != null\) && \(perm", l)][-1]
calls = [i for i, l in enumerate(L, 1) if i < g and re.search(r":= f_has__\d+\(|^  f_has__", l)]
print("run", g, "calls", calls, L[calls[-1]-1])
for tag, dst, blk in (("run+first row before the last call", calls[-1]-1, [g, g+1, g+2, g+3]), ("run before the last call", calls[-1]-1, [g, g+1, g+2])):
    o = []
    for n in full:
        if n in blk: continue
        o.append(n)
        if n == dst: o += blk
    show(tag, *permute(t, m, o))
# a call among the rows behind the run
o = []
for n in full:
    if n == calls[-1]: continue
    o.append(n)
    if n == g+4: o.append(calls[-1])
show("the call moved among the rows", *permute(t, m, o))
r = [x for x in m.split("\n") if x.startswith(f"{g+4}\t")][0]
blank = next(i for i in range(g+4, len(L)) if not L[i-1].strip())
p = lint(t, m + f"{blank}\t" + r.split("\t", 1)[1] + "\n"); print("map row on blank line", blank, [x[:200] for x in p])
