import re,sys
sys.argv=['x']; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r1')
from cmp import NEW,BASE,LM,S,NEST
from pathlib import Path
def lint(t,m): return NEW.lint_vpr(t,m,'F','F.map')
D=S/'audit-fl/demo'
for n in ('drop','drop_m','beside','plain'):
    t=(D/f'{n}.vpr').read_text(); mp=D/f'{n}.vpr.map'; m=mp.read_text() if mp.exists() else None
    print(n,'f2',len(lint(t,m)),'base',len(BASE.lint_vpr(t,m,'F','F.map')))
p=S/'f2-wt/scripts/testdata/predicates/deep_payload_d2.vpr'; t=p.read_text(); mt=Path(str(p)+'.map').read_text(); ls=t.split('\n')
print('own',lint(t,mt)[:2])
PAY=re.compile(r"^(\s*)assert \((.+?) != null\) ==> \(\((.+) != null\) ==> \(block_of\((.+)\) != block_of\((\w[\w$]*)\)\)\)$")
rows=[(i,m) for i,l in enumerate(ls) if (m:=PAY.match(l))]
print(len(rows),'payload rows')
def move(i,j):
    """line i moved to stand before line j (0-based), the map following"""
    order=list(range(len(ls))); x=order.pop(i); j2=j if j<i else j-1; order.insert(j2,x); new=[ls[k] for k in order]; pos={k+1:n+1 for n,k in enumerate(order)}
    out=[]
    for e in mt.split('\n'):
        f=e.split('\t')
        if f[0].isdigit(): f[0]=str(pos.get(int(f[0]),int(f[0]))); out.append((int(f[0]),'\t'.join(f)))
        elif e: out.append((0,e))
    return '\n'.join(new),'\n'.join(x for _k,x in sorted(out,key=lambda z:z[0]))+'\n'
def edit(i,l): x=list(ls); x[i]=l; return '\n'.join(x),mt
heads=[i for i,l in enumerate(ls) if re.match(r"^\s*if \(perm\(PL_",l)]
def rootof(i): return max(h for h in heads if h<i)
done=set()
for i,m in rows:
    ind=len(m.group(1)); r=rootof(i); level=(ind-len(re.match(r'\s*',ls[r]).group(0)))//2
    key=(level,m.group(2),m.group(5),r)
    res={}
    res['drop']=lint('\n'.join(ls[:i]+['']+ls[i+1:]),mt)
    f=next(k for k in range(i,len(ls)) if ls[k].startswith(m.group(1)+'fold acc('))
    res['after fold']=lint(*move(i,f+1)); res['before root head']=lint(*move(i,r)); res['head of root block']=lint(*move(i,r+1))
    h=next((k for k in range(i,r,-1) if '(perm(PL_' in ls[k] and ls[k].startswith(m.group(1)+'assert')),None)
    if h: res['before held']=lint(*move(i,h)); res['after held']=lint(*move(i,h+1))
    close=next(k for k in range(r+1,len(ls)) if ls[k]==re.match(r'\s*',ls[r]).group(0)+'}'); res['after root block']=lint(*move(i,close+1))
    res['guard dropped']=lint(*edit(i,f"{m.group(1)}assert ({m.group(3)} != null) ==> (block_of({m.group(4)}) != block_of({m.group(5)}))"))
    res['eq']=lint(*edit(i,ls[i].replace('!= block_of(','== block_of(')))
    res['site other']=lint(*edit(i,ls[i].replace(f'block_of({m.group(5)})','block_of(null)')))
    res['true']=lint(*edit(i,m.group(1)+'assert true')); res['tail true']=lint(*edit(i,f"{m.group(1)}assert ({m.group(2)} != null) ==> true"))
    x=list(ls); x.insert(i,ls[i]); res['double']=lint('\n'.join(x),'\n'.join('\t'.join([str(int(e.split('\t')[0])+(1 if int(e.split('\t')[0])>i else 0))]+e.split('\t')[1:]) if e.split('\t')[0].isdigit() else e for e in mt.split('\n')))
    print('level',level,'line',i+1,'site',m.group(5),{k:(len(v) or 'ACCEPTED') for k,v in res.items()},flush=True)
