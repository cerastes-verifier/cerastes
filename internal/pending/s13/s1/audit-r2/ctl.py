# controls: the same change to the older block over a variable, judged by Commit 1's lint; a chain in a lemma, in a __wf body, in another method; nested loops
import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
TD=S/'v3-wt/scripts/testdata/predicates'; V=S/'audit-r2/vpr'
t,mt=read(TD/'chain_node.vpr'); ls=t.split('\n'); ch=blocks(ls); allch={x for h,_ in ch for x in (h,h+1,h+2)}
t0,m0=order(ls,mt,[i for i in range(len(ls)) if i not in allch]); l0=t0.split('\n'); h,m=blocks(l0,VUNF)[0]; print('base clean',len(L(BASE,t0,m0)),'own block',h+1)
A=list(range(len(l0)))
for s in (['  }','  else { }'],['  } else { }'],['  }','  else {','    assert true','  }']):
    print('BASE own else',s,len(L(BASE,*order(l0,m0,A[:h+2]+s+A[h+3:]))))
es=m0.split('\n'); k=next(i for i,e in enumerate(es) if e.split('\t')[0]==str(h+2)); e=es[k].split('\t')
x=list(es); x[k]='\t'.join(e[:6]+['something else']); print('BASE own msg',len(L(BASE,t0,'\n'.join(x))))
x=list(es); x.insert(k,'\t'.join([str(h+1)]+e[1:])); print('BASE own entry on head',len(L(BASE,t0,'\n'.join(x))))
# chain in a lemma (the eb_ alarm set aside)
class R:
    def __init__(s,p): s.p=p
    def match(s,c): return s.p.match(c) or re.match(r"^\s*(eb_[0-9]+) := ",c)
NEW.LEMMA_ASSIGN_RE=R(NEW.LEMMA_ASSIGN_RE)
t2,m2=read(V/'l6_ns.cpp.c++20.v3.vpr'); l2=t2.split('\n'); print('l6 clean',len(L(NEW,t2,m2)))
lem=next(i for i,l in enumerate(l2) if l.startswith('// C/C++ lemma')); i0=next(i for i in range(lem,len(l2)) if l2[i].strip()=='v_s__0 := p_s__0')
h2,_=blocks(l2)[0]; B=list(range(len(l2)))
for nm,k in (('lemma',i0+1),('lemma end',next(i for i in range(lem,len(l2)) if 'label l_end' in l2[i]))):
    r=L(NEW,*dup(l2,m2,B[:k]+[h2,h2+1,h2+2]+B[k:])); print('chain in',nm,len(r),[x[:200] for x in r[:2]])
wf=[i for i,l in enumerate(l2) if re.match(r'method f_behind__\d+__wf',l)][0]; k=next(i for i in range(wf,len(l2)) if l2[i]=='{')+1
r=L(NEW,*dup(l2,m2,B[:k]+[h2,h2+1,h2+2]+B[k:])); print('chain in __wf',len(r),[x[:200] for x in r[:2]])
bl=[x.replace('v_s__0','p_s__0') for x in l2[h2:h2+3]]; r=L(NEW,*order(l2,m2,B[:k]+bl+B[k:])); print('chain over the formal in __wf',len(r),[x[:200] for x in r[:2]])
r=L(NEW,*order(l2,m2,B[:h2]+bl+B[h2+3:])); print('chain over the formal in f',len(r),[x[:200] for x in r[:2]])
# nested loops: a run (own + chain) at every place of `nested`, against the base's own block
t3,m3=read(V/'a3_loops.c.c23.v3.vpr'); l3=t3.split('\n'); print('a3 clean',len(L(NEW,t3,m3)))
