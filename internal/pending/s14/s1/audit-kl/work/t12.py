# parity: a dropped line that no rule sees in the new text, is it unseen by the base lint in the base text of the same program?
import h, mut, re, collections
N=h.load("snap"); R="tests/memory/negative/own_list_loop_walk_keeps.c.c23.vpr"
new=mut.F(h.S/"il-analyst-l-b/regen"/R); old=mut.F(h.S/"base/vpr"/R)
def drops(L,f):
    code=[r[0].split("//")[0].strip() for r in f.rows]; a=next(i for i,c in enumerate(code) if c.startswith("method f_nodes_last")); b=next(i for i in range(a,len(code)) if f.rows[i][0]=="}")
    out=collections.Counter()
    for i in range(a+1,b):
        s=code[i]
        if not s or s in "{}" or s.endswith("{"): continue
        if not mut.run(L,f.rows[:i]+f.rows[i+1:],f.head): out[s]+=1
    return out
n=drops(N,new); B=h.load("base"); assert not mut.run(B,old.rows,old.head); o=drops(B,old)
extra=n-o
print("accepted drops: new",sum(n.values()),"base",sum(o.values()),"only in new",sum(extra.values()))
for k,v in extra.items(): print("  NEW",v,k[:170])
for k,v in (o-n).items(): print("  BASE ONLY",v,k[:170])
