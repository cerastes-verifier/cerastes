import re,sys
sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/tools')
import unnest as U
from pathlib import Path
R=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/f1/vpr'); n=0
for p in sorted(R.rglob('*.c23.vpr')):
    t=p.read_text()
    if 'if (perm(PL_' not in t: continue
    n+=1
    L=t.split('\n'); f=U.File(L,U.read_map(Path(str(p)+'.map'))); fo=[]; U.find_folds(U.parse(L),fo); d1=dn=0
    for nd,sib,at in fo:
        m=U.ROOT_HEAD.match(nd.text); a=m.group(2); sites=[s for s,_ in U.root_sites(f,sib,at,a)]
        if not sites: continue
        b=U.read_body(f,nd.kids,a,m.group(1),0,sites)
        leaf=re.compile(r"^assert \("+re.escape(a)+r" != null\) ==> \(\((loc\(member\("+re.escape(a)+r", \d+\), 0\)\.v_\w+) != null\) ==> ")
        pay={k.group(1) for x,_ in b.items for k in [leaf.match(x)] if k and k.group(1) not in b.links}
        if pay:
            if b.kids: dn+=1
            else: d1+=1
    if d1 or dn: print(str(p.relative_to(R)),'root folds with payload and sites: d=1:',d1,' d>1:',dn)
print('files with a fold on demand',n)
