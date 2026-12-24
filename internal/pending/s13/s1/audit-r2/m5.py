# the run own block + chain (built by the lint's own head builder), and the chain alone, at every place of the fixtures that hold no chain (landing, loop entry and back edge, two levels): NEW against Commit 1's own block
import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
TD=S/'v3-wt/scripts/testdata/predicates'; out=open(S/'audit-r2/mut/m5.jsonl','w')
for name in ('deep_landing_d2.vpr','deep_loop_d2.vpr'):
    t,mt=read(TD/name); ls=t.split('\n'); print(name,'new',len(L(NEW,t,mt)),'base',len(L(BASE,t,mt)))
    src,decls,_a,_b=NEW.masked_source(t); shapes=NEW.predicate_shapes(src,decls)
    own=[(h,NEW.PRED_FOLD_RE.match(ls[h+1])) for h,_ in blocks(ls,VUNF)]; seen=set()
    for h,m in own:
        v,q=m['a'],m['pred']; meth=max(i for i in range(h) if ls[i].startswith('method ')); end=min(i for i in range(h,len(ls)) if ls[i]=='}')
        if (v,meth) in seen: continue
        seen.add((v,meth)); e=shapes[q].nested[0]; path=(v,((e.k,'v_'+e.t),)); a=f"loc(member({v}, {e.k}), 0).v_{e.t}"
        chain=[NEW.chain_unfold_head(path,e.callee,shapes),f"  unfold acc({e.callee}({a}), write)",'}']; o=[ls[h].strip(),'  '+ls[h+1].strip(),'}']
        entry=next(x for x in mt.split('\n') if x.split('\t')[0]==str(h+2)).split('\t')[1:]
        body=next(i for i in range(meth,end) if ls[i]=='{'); A=list(range(len(ls)))
        def put(k,run):
            nt,nm=order(ls,mt,A[:k]+['  '+x for x in run]+A[k:]); bl=[x for x in nm.split('\n') if x]
            for j,x in enumerate(run):
                if 'unfold acc' in x:
                    n=k+j+1; i=next((i for i,y in enumerate(bl) if y.split('\t')[0].isdigit() and int(y.split('\t')[0])>n),len(bl)); bl.insert(i,'\t'.join([str(n)]+entry))
            return nt,'\n'.join(bl)+'\n'
        for k in range(body+1,end+1):
            r1=L(NEW,*put(k,o+chain)); r2=L(NEW,*put(k,chain)); b=L(BASE,*put(k,o))
            out.write(json.dumps(dict(f=name,v=v,at=k,ctx=ls[k-1].strip()[:80],nxt=ls[k].strip()[:80],run=len(r1),alone=len(r2),base=len(b),first=(r1 or [''])[0][:200],falone=(r2 or [''])[0][:200]))+'\n'); out.flush()
    print(name,'done',flush=True)
print('DONE')
