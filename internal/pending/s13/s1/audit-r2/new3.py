import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
R=S/'v3/vpr'
for p in sorted(R.rglob('*.vpr')):
    q=S/'v2/vpr'/p.relative_to(R)
    if not q.exists() or q.read_text()!=p.read_text() or not Path(str(q)+'.map').exists() or Path(str(q)+'.map').read_text()!=Path(str(p)+'.map').read_text():
        t,m=read(p); r=L(NEW,t,m); print(p.relative_to(R),'problems',len(r),[x[:200] for x in r[:1]])
