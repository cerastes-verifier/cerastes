import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
for p in sorted((S/'audit-r2/vpr').glob('own_via_lemma*.vpr')):
    t,m=read(p)
    for n,mod in (('new',NEW),('commit1',BASE)):
        r=L(mod,t,m); print(p.name,n,'problems',len(r)); [print('   ',x[:420]) for x in r[:4]]
