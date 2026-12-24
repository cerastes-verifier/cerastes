# moves: the chain's run at every place of its method: NEW on it, BASE on the older block over the root variable at the same place (chain blocks erased)
import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
part,parts=int(sys.argv[1]),int(sys.argv[2])
TD=S/'v3-wt/scripts/testdata/predicates'; ST=S/'v3/st'; T=S/'v2/vpr/tests/memory'
fs=[TD/'chain_loop.vpr',ST/'s13v_holder_verifies.vpr',TD/'chain_node.vpr',T/'own_via_loop_peek.c.c23.vpr',ST/'s13v_switch_verifies.vpr',TD/'chain_holder.vpr',T/'own_via_free_leaf.c.c23.vpr',TD/'chain_switch.vpr',T/'own_via_loop_value_before.c.c23.vpr',ST/'s13v_mutual_pair_verifies.vpr']
fs=fs[part::parts]
out=open(S/f'audit-r2/mut/m2.{part}.jsonl','w')
FIRST=re.compile(r"perm\(loc\(member\(.+, ([0-9]+)\), 0\)\.(v_\w+)\) == none\)\) && \(perm\((PL_\w+)\(")
for f in fs:
    t,mt=read(f); ls=t.split('\n'); assert not L(NEW,t,mt),f
    ch=blocks(ls); allch={x for h,_m in ch for x in (h,h+1,h+2)}
    A=[i for i in range(len(ls)) if i not in allch]
    t0,m0=order(ls,mt,A); b0=L(BASE,t0,m0); 
    if b0: print('base not clean without chains',f,b0[:1])
    for h,m in ch:
        rootv,st=NEW.link_path(m['v'])
        if len(st)!=1: continue
        fm=FIRST.search(ls[h]); ind=m['ind'][:-2]
        own=[f"{ind}if ((({rootv} != null) && (perm(loc(member({rootv}, {fm[1]}), 0).{fm[2]}) == none)) && (perm({m['q']}({rootv})) >= write)) {{",f"{m['ind']}unfold acc({m['q']}({rootv}), write)",ind+'}']
        # the run in the file: with the root's own block in front, if one stands there
        withown = h>=3 and ls[h-2].strip()==f"unfold acc({m['q']}({rootv}), write)"
        meth=max(i for i in range(h) if ls[i].startswith('method ')); 
        end=min(i for i in range(h,len(ls)) if ls[i]=='}')
        rest=[i for i in A if i not in ((h-3,h-2,h-1) if withown else ())]
        run=([h-3,h-2,h-1] if withown else [])+[h,h+1,h+2]
        lo=rest.index(meth)
        for k in range(lo,len(rest)+1):
            if k<len(rest) and rest[k]>end+3: break
            nt,nm=order(ls,mt,rest[:k]+run+rest[k:]); rn=L(NEW,nt,nm)
            ctx=ls[rest[k-1]].strip()[:90]; nxt=ls[rest[k]].strip()[:90] if k<len(rest) else ''
            d=dict(f=Path(f).name,cls='move',at=k,h=h,withown=withown,ctx=ctx,nxt=nxt,new=len(rn),first=(rn[0][:200] if rn else ''))
            if not rn:
                # the oracle: the own block with a map entry `unfold.failed` of its own
                bt,bm=order(ls,mt,rest[:k]+own+rest[k:]); 
                e=next(x for x in mt.split('\n') if x.split('\t')[0]==str(h+2)).split('\t'); e[0]=str(k+2)
                bl=bm.split('\n'); 
                j=next((i for i,x in enumerate(bl) if x.split('\t')[0].isdigit() and int(x.split('\t')[0])>k+2),len([x for x in bl if x]))
                bl.insert(j,'\t'.join(e)); rb=L(BASE,bt,'\n'.join(bl)); d.update(base=len(rb),bfirst=(rb[0][:200] if rb else ''))
            out.write(json.dumps(d)+'\n')
        out.flush()
    print(f,'done',flush=True)
print('DONE')
