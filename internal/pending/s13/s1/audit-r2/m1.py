import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
sys.path.insert(0,str(S/'v3-wt/scripts'))
import lint_mutate as lm
part,parts,MODE=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3]
fs=sorted(l.strip() for l in open('/tmp/claude-1000/s/308023581732/scratchpad/chainfiles.txt'))
fs=[f for f in fs if '.c++20.' not in f]+[str(p) for p in sorted((S/'v3-wt/scripts/testdata/predicates').glob('chain_*.vpr'))]
if MODE=='small':
    fs=[f for f in fs if '/vpr/' in f]
elif MODE=='full': fs=[f for f in fs if '/v2/st/' in f and ('switch' in f or 'mutual' in f or 'tree_second' in f)]+[f for f in fs if 'testdata' in f and ('loop' in f or 'node' in f or 'holder' in f)]
fs=fs[part::parts]
SMALL={'drop','swap','weaken','amount','fold','path-both','pred-both','block doubled','two unfolds','map','oneline','regroup'}
out=open(S/f'audit-r2/mut/m1.{MODE}.{part}.jsonl','w')
def conj(head): return lm._conjuncts(head.strip()[4:-3])
def headof(ind,cs): return lm._chain_head(ind,cs)
def swap(x,a,b): return x.replace(a,b)
n_mut=0
for f in fs:
    t,mt=read(f); ls=t.split('\n')
    if L(NEW,t,mt): print('NOT CLEAN',f); continue
    short=f.split('/')[-1]
    locs=lambda b: sorted(set(re.findall(r"(?<![\w$'.])(?:v_[\w$]+__[0-9]+|t__[0-9]+|p_[\w$]+__[0-9]+|r__[\w]*)(?![\w$'])", '\n'.join(ls))))
    preds=sorted(set(re.findall(r"^predicate (PL?_\w+__[0-9]+)",t,re.M)))
    ptypes=sorted(set(re.findall(r"v_ptr_struct_\w+",t)))+['v_int','v_ptr_struct_9_zz']
    def emit(cls,desc,nt,nm):
        global n_mut
        if nt==t and nm==mt: return
        if MODE=='small':
            if cls not in SMALL: return
            if cls=='swap' and int(desc.split(',')[1])-int(desc.split(':')[1].split(',')[0])!=1: return
            if cls=='amount' and '1/2' not in desc: return
            if cls=='path-both' and not re.search(r'root (null|t__|p_|v_)|member [012]|removed|doubled',desc): return
            if cls=='map' and not re.search('cat perm|missing|id\\+cat|second',desc): return
        n_mut+=1
        r=L(NEW,nt,nm)
        out.write(json.dumps(dict(f=short,cls=cls,desc=desc,n=len(r),first=(r[0][:160] if r else ''),acc=not r))+'\n')
        if not r: (S/'audit-r2/mut/acc').mkdir(exist_ok=True)
    def ed(d): x=list(ls); [x.__setitem__(k,v) for k,v in d.items()]; return '\n'.join(x),mt
    for h,m in blocks(ls):
        ind=m['ind'][:-2]; cs=conj(ls[h]); q,v=m['q'],m['v']; assert headof(ind,cs)==ls[h],(f,h)
        N=len(cs)
        for i in range(N):
            emit('drop',f'{h+1}:{i}',*ed({h:headof(ind,cs[:i]+cs[i+1:])}))
            emit('true',f'{h+1}:{i}',*ed({h:headof(ind,cs[:i]+['true']+cs[i+1:])}))
            for j in range(N+1): emit('double',f'{h+1}:{i}->{j}',*ed({h:headof(ind,cs[:j]+[cs[i]]+cs[j:])}))
            for j in range(i+1,N):
                if cs[i]!=cs[j]:
                    x=list(cs); x[i],x[j]=x[j],x[i]; emit('swap',f'{h+1}:{i},{j}',*ed({h:headof(ind,x)}))
            for a,bs in ((' > none',(' >= none',' != none',' == none',' > 1/2',' >= write',' == write')),(' == none',(' <= none',' < write',' >= none',' != write',' > none')),(' >= write',(' > none',' >= 1/2',' >= none',' == write',' > 1/2',' >= wildcard')),(' != null',(' == null',' != v_zz__9'))):
                if cs[i].endswith(a):
                    for b in bs: emit('weaken',f'{h+1}:{i}{a}->{b}',*ed({h:headof(ind,cs[:i]+[cs[i][:-len(a)]+b]+cs[i+1:])}))
            emit('neg',f'{h+1}:{i}',*ed({h:headof(ind,cs[:i]+['!('+cs[i]+')']+cs[i+1:])}))
        # grouping
        r=cs[-1]
        for c in reversed(cs[:-1]): r=f"({c}) && ({r})"
        emit('regroup',f'{h+1}',*ed({h:f"{ind}if ({r}) {{"}))
        emit('or',f'{h+1}',*ed({h:ls[h].replace(') && (',') || (',1)})); 
        k=ls[h].rfind(') && ('); emit('or',f'{h+1}last',*ed({h:ls[h][:k]+') || ('+ls[h][k+6:]}))
        # path changes: head only, body only, both
        steps=NEW.link_path(v); root,st=steps
        def pth(root,st):
            x=root
            for kk,ff in st: x=f"loc(member({x}, {kk}), 0).{ff}"
            return x
        alts=[]
        for o in locs(None): 
            if o!=root: alts.append((f'root {o}',o,st))
        alts.append(('root null','null',st)); alts.append(('root undeclared','v_nope__77',st))
        for i in range(len(st)):
            for kk in ('0','1','2','3','7'):
                if kk!=st[i][0]: alts.append((f'step{i} member {kk}',root,st[:i]+((kk,st[i][1]),)+st[i+1:]))
            for ff in ptypes:
                if ff!=st[i][1]: alts.append((f'step{i} field {ff}',root,st[:i]+((st[i][0],ff),)+st[i+1:]))
            alts.append((f'step{i} removed',root,st[:i]+st[i+1:]))
            alts.append((f'step{i} doubled',root,st[:i+1]+st[i:]))
        for d,rt,s2 in alts:
            v2=pth(rt,s2)
            emit('path-body',f'{h+1} {d}',*ed({h+1:f"{m['ind']}unfold acc({q}({v2}), write)"}))
            # head rebuilt by the lint's own builder with that path (both consistent)
            sh=NEW.pred_shapes if hasattr(NEW,'pred_shapes') else None
            hd=[f"{rt} != null"]; node=rt
            for kk,ff in s2:
                node=f"loc(member({node}, {kk}), 0).{ff}"; hd+= [f"perm({node}) > none",f"{node} != null"]
            tail=cs[-2]; tm=re.fullmatch(r"perm\(loc\(member\((.+), ([0-9]+)\), 0\)\.(v_\w+)\) == none",tail)
            hd+= [f"perm(loc(member({node}, {tm[2]}), 0).{tm[3]}) == none", f"perm({q}({node})) >= write"]
            H=headof(ind,hd)
            emit('path-head',f'{h+1} {d}',*ed({h:H}))
            emit('path-both',f'{h+1} {d}',*ed({h:H,h+1:f"{m['ind']}unfold acc({q}({v2}), write)"}))
        tm=re.fullmatch(r"perm\(loc\(member\((.+), ([0-9]+)\), 0\)\.(v_\w+)\) == none",cs[-2])
        for kk in ('0','1','2','3'):
            if kk!=tm[2]: emit('firstcell',f'{h+1} member {kk}',*ed({h:headof(ind,cs[:-2]+[f"perm(loc(member({v}, {kk}), 0).{tm[3]}) == none"]+cs[-1:])}))
        for ff in ptypes+['d_ptr_struct_0_node']:
            if ff!=tm[3]: emit('firstcell',f'{h+1} field {ff}',*ed({h:headof(ind,cs[:-2]+[f"perm(loc(member({v}, {tm[2]}), 0).{ff}) == none"]+cs[-1:])}))
        for p in preds+['PL_zz__99','P_zz__3']:
            if p!=q:
                b=f"{m['ind']}unfold acc({p}({v}), write)"; H=headof(ind,cs[:-1]+[f"perm({p}({v})) >= write"])
                emit('pred-body',f'{h+1} {p}',*ed({h+1:b})); emit('pred-head',f'{h+1} {p}',*ed({h:H})); emit('pred-both',f'{h+1} {p}',*ed({h:H,h+1:b}))
        # body
        U=ls[h+1]; I=m['ind']
        for a in ('1/2','none','wildcard','write - none','1/1','1 * write'): emit('amount',f'{h+1} {a}',*ed({h+1:U.replace(', write)',f', {a})')}))
        emit('amount',f'{h+1} plain',*ed({h+1:f"{I}unfold {q}({v})"}))
        emit('fold',f'{h+1}',*ed({h+1:U.replace('unfold','fold')}))
        A=list(range(len(ls)))
        def ins(k,*new): return order(ls,mt,A[:k]+list(new)+A[k:])
        emit('two unfolds',f'{h+1}',*dup(ls,mt,A[:h+2]+[h+1]+A[h+2:]))
        emit('two unfolds',f'{h+1} nomap',*ins(h+2,U))
        for s in ('assert true','assume false','inhale false','exhale true',f'fold acc({q}({v}), write)',f'exhale acc({q}({v}), write)','var zz: Int','label l9','goto l_end',f'unfold acc({q}({root}), write)',f'fold acc({q}(null), write)'):
            emit('body stmt',f'{h+1} after {s}',*ins(h+2,I+s)); emit('body stmt',f'{h+1} before {s}',*ins(h+1,I+s))
        emit('body empty',f'{h+1}',*order(ls,mt,A[:h+1]+A[h+2:]))
        for s in (['} else { }'],['} else {',I+'assert true',ind+'}'],['} else {',I+'assume false',ind+'}'],['}',ind+'else { }'],['}',ind+'else {',I+'assert true',ind+'}'],['}',ind+'else {',I+'assume false',ind+'}'],['} assume false'],['} // x'],['}',ind+f'if (true) {{',I+'assert true',ind+'}']):
            x=[ind+s[0]]+s[1:]; emit('else',f'{h+1} {s}',*order(ls,mt,A[:h+2]+x+A[h+3:]))
        emit('oneline',f'{h+1}',*order(ls,mt,A[:h]+[ls[h]+' '+U.strip()+' }']+A[h+3:]))
        # map
        es=[e for e in mt.split('\n')]; at=[k for k,e in enumerate(es) if e.split('\t')[0]==str(h+2)]
        for k in at:
            e=es[k].split('\t')
            for what,g in (('cat permission',[e[0],e[1],'permission']+e[3:]),('cat leak',[e[0],e[1],'leak']+e[3:]),('id assert',[e[0],'assert.failed']+e[2:]),('id fold',[e[0],'fold.failed']+e[2:]),('id+cat',[e[0],'assert.failed','permission']+e[3:]),('msg',e[:6]+['something else']),('msg other path',e[:6]+[e[6].replace('->','.')]),('line 0',e[:4]+['0']+e[5:])):
                x=list(es); x[k]='\t'.join(g); emit('map',f'{h+1} {what}',t,'\n'.join(x))
            x=list(es); del x[k]; emit('map',f'{h+1} missing',t,'\n'.join(x))
            x=list(es); x.insert(k,es[k]); emit('map',f'{h+1} twice',t,'\n'.join(x))
            x=list(es); x.insert(k+1,'\t'.join([e[0],'assert.failed','permission']+e[3:])); emit('map',f'{h+1} second user entry',t,'\n'.join(x))
            x=list(es); x.insert(k,'\t'.join([str(h+1)]+e[1:])); emit('map',f'{h+1} entry on head',t,'\n'.join(x))
        # whole block
        emit('block dropped',f'{h+1}',*order(ls,mt,A[:h]+A[h+3:]))
        emit('block doubled',f'{h+1}',*dup(ls,mt,A[:h+3]+A[h:h+3]+A[h+3:]))
        rest=A[:h]+A[h+3:]
        for k in (range(len(rest)+1) if MODE=='moves' else ()):
            if k==h: continue
            ctx=ls[rest[k-1]].strip()[:90] if k else ''; nxt=ls[rest[k]].strip()[:90] if k<len(rest) else ''
            nt,nm=order(ls,mt,rest[:k]+[h,h+1,h+2]+rest[k:]); n_mut+=1
            r=L(NEW,nt,nm); out.write(json.dumps(dict(f=short,cls='move',desc=f'{h+1}->{k}',at=k,h=h,ctx=ctx,nxt=nxt,n=len(r),first=(r[0][:160] if r else ''),acc=not r))+'\n')
    out.flush(); print(short,n_mut,flush=True)
print('DONE',n_mut)
