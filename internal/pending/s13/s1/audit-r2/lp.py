import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
for p in sorted((S/'audit-r2/vpr').glob('*.v3.vpr')):
    t,m=read(p); r=L(NEW,t,m); print(p.name,'chains',len(blocks(t.split('\n'))),'problems',len(r)); [print('   ',x[:420]) for x in r[:4]]
