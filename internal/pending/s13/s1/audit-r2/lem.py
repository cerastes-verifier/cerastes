import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
old=NEW.LEMMA_ASSIGN_RE.pattern; print(old)
NEW.LEMMA_ASSIGN_RE=re.compile(old.replace('v_',r'(?:eb_\d+(?= := )|v_',1)+')' if False else old)
V=S/'audit-r2/vpr'
class R:
    def __init__(s,p): s.p=p
    def match(s,c): return s.p.match(c) or re.match(r"^\s*(eb_[0-9]+) := ",c)
NEW.LEMMA_ASSIGN_RE=R(NEW.LEMMA_ASSIGN_RE)
for f in sorted(list(V.glob('l*_*.v3.vpr'))+list(V.glob('own_via_lemma*.v3.vpr'))):
    t,m=read(f); r=L(NEW,t,m); print(f.name,len(r)); [print('   ',x[:300]) for x in r[:9]]
f=V/'own_via_lemma_holder.c.c23.v3.vpr'; t,m=read(f)
for a,b in (('eb_1 := loc(member(p_s__0, 0), 0).v_ptr_struct_0_node','eb_1 := null'),('eb_1 := loc(member(p_s__0, 0), 0).v_ptr_struct_0_node','eb_1 := p_s__0'),('eb_1 := loc(member(p_s__0, 0), 0).v_ptr_struct_0_node','eb_1 := loc(member(v_s__0, 0), 0).v_ptr_struct_0_node'),('eb_1 := loc(member(p_s__0, 0), 0).v_ptr_struct_0_node','eb_1 := loc(member(p_s__0, 1), 0).v_ptr_struct_0_node')):
    assert a in t; r=L(NEW,t.replace(a,b),m); print(b,len(r),[x[:160] for x in r[:2]])
