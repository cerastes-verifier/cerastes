import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
fs=[l.strip() for l in open('/tmp/claude-1000/s/308023581732/scratchpad/chainfiles.txt')]
for f in sorted(fs):
    t,m=read(f); a=time.time(); r=L(NEW,t,m); b=time.time(); rb=L(BASE,t,m); 
    ls=t.split('\n'); print(f.split('/v2/')[1], len(ls),'chains',len(blocks(ls)),'new',len(r),r[:1],'base',len(rb),'t=%.2f'%(b-a),flush=True)
