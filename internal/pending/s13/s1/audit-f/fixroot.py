# adds (C2, payloads) at the ROOT of every fold on demand with block sites: the row of the nested blocks, right before the root's own fold
import re,sys
sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/tools')
import unnest as U
from pathlib import Path
src,dst=sys.argv[1:3]
L=Path(src).read_text().split('\n'); f=U.File(L,U.read_map(Path(src+'.map')))
fo=[]; U.find_folds(U.parse(L),fo); ins=[]
for n,sib,at in fo:
    m=U.ROOT_HEAD.match(n.text); a=m.group(2); sites=[s for s,_ in U.root_sites(f,sib,at,a)]
    b=U.read_body(f,n.kids,a,m.group(1),0,sites)
    leaf=re.compile(r"^assert \("+re.escape(a)+r" != null\) ==> \(\((loc\(member\("+re.escape(a)+r", \d+\), 0\)\.v_\w+) != null\) ==> ")
    pay=[]
    for t,_ in b.items:
        k=leaf.match(t)
        if k and k.group(1) not in b.links and k.group(1) not in pay: pay.append(k.group(1))
    rows=[f'    assert ({a} != null) ==> (({p} != null) ==> (block_of({p}) != block_of({q})))' for p in pay for q in sites]
    ins.append((n.kids[-1].idx,rows)); 
for i,rows in sorted(ins,reverse=True): L[i:i]=rows
Path(dst).write_text('\n'.join(L)); print(dst.split('/')[-1],[len(r) for _,r in ins])
