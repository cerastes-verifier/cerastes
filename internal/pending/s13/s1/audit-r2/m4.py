# a run (own block + chain, or a holder's chain) at every place of the loop functions of my probes: NEW, and Commit 1 on the older block over the same root
import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
V=S/'audit-r2/vpr'; out=open(S/'audit-r2/mut/m4.jsonl','w')
FIRST=re.compile(r"perm\(loc\(member\(.+, ([0-9]+)\), 0\)\.(v_\w+)\) == none\)\) && \(perm\((PL_\w+)\(")
for name,meth_rx in (('a3_loops.c.c23.v3.vpr',r'method f_(nested|build|hold_once)__'),('a2_switch.c.c23.v3.vpr',r'method f_eat__')):
    t,mt=read(V/name); ls=t.split('\n'); assert not L(NEW,t,mt)
    ch=blocks(ls); allch={x for h,_ in ch for x in (h,h+1,h+2)}; A=[i for i in range(len(ls)) if i not in allch]
    t0,m0=order(ls,mt,A); print(name,'base without chains',len(L(BASE,t0,m0)))
    done=set()
    for h,m in ch:
        rootv,st=NEW.link_path(m['v'])
        if len(st)!=1: continue
        meth=max(i for i in range(h) if ls[i].startswith('method '))
        if not re.match(meth_rx,ls[meth]) or '__wf' in ls[meth].split('(')[0] or (meth,rootv) in done: continue
        done.add((meth,rootv)); end=min(i for i in range(h,len(ls)) if ls[i]=='}')
        fm=FIRST.search(ls[h]); I=m['ind']; ind=I[:-2]
        own=[f"{ind}if ((({rootv} != null) && (perm(loc(member({rootv}, {fm[1]}), 0).{fm[2]}) == none)) && (perm({m['q']}({rootv})) >= write)) {{",f"{I}unfold acc({m['q']}({rootv}), write)",ind+'}']
        withown=h>=3 and ls[h-2].strip()==own[1].strip()
        body=next(i for i in range(meth,end) if ls[i]=='{')
        runs={'as emitted':([h-3,h-2,h-1] if withown else [])+[h,h+1,h+2]}
        if withown: runs['chain alone']=[h,h+1,h+2]
        for k in range(A.index(body)+1,A.index(end)+1):
            for rn,run in runs.items():
                nt,nm=dup(ls,mt,A[:k]+run+A[k:]); r=L(NEW,nt,nm)
                d=dict(f=name,m=ls[meth][:30],root=rootv,run=rn,at=k,ctx=ls[A[k-1]].strip()[:80],nxt=ls[A[k]].strip()[:80],new=len(r),first=r[0][:220] if r else '')
                if not r:
                    bt,bm=order(ls,mt,A[:k]+own+A[k:]); e=next(x for x in mt.split('\n') if x.split('\t')[0]==str(h+2)).split('\t'); e[0]=str(k+2)
                    bl=[x for x in bm.split('\n') if x]; j=next((i for i,x in enumerate(bl) if x.split('\t')[0].isdigit() and int(x.split('\t')[0])>k+2),len(bl)); bl.insert(j,'\t'.join(e))
                    rb=L(BASE,bt,'\n'.join(bl)+'\n'); d.update(base=len(rb),bfirst=rb[0][:220] if rb else '')
                    # in a loop?
                    d['loops']=[(lp.open,lp.close) for x in [NEW.masked_source(nt)] for dd in x[1] if dd.kind=='method' and dd.has_body for lp in NEW.viper_loops(x[0],dd) if lp.open<k+1<lp.close]
                out.write(json.dumps(d)+'\n'); out.flush()
    print(name,'done',flush=True)
print('DONE')
