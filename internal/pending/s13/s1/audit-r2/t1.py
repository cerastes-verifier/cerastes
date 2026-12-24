import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
p=S/'audit-r2/vpr/t1_two_types.c.c23.v3.vpr'; t,m=read(p); ls=t.split('\n'); print('emitted: new',len(L(NEW,t,m)),'commit 1',len(L(BASE,t,m)))
UN=re.compile(r"\(?acc\((PL_\w+)\((loc\(member\((p_\w+), [0-9]+\), 0\)\.v_ptr_struct_\w+)\), write\)")
def drop(line,root):
    for q,leaf,r in UN.findall(line):
        if r==root: line=line.replace(f"acc({q}({leaf}), write)",'true').replace(f"acc(lvloc(block_of({leaf})).lv, write)",'true')
    return line
f=next(i for i,l in enumerate(ls) if l.startswith('method f_drop')); 
req=[i for i in range(f,f+12) if ls[i].lstrip().startswith(('requires','ensures')) and 'acc(PL_' in ls[i]]
for i in req:
    for root in sorted({x[2] for x in UN.findall(ls[i])}):
        x=list(ls); x[i]=drop(ls[i],root); nt='\n'.join(x); r=L(NEW,nt,m); b=L(BASE,nt,m); print(ls[i].split()[0],root,'dropped: new',len(r),'commit1',len(b),[y[:150] for y in r[:1]])
        if root=='p_s__0' and ls[i].lstrip().startswith('requires'): (S/'audit-r2/vpr/t1_dropped.vpr').write_text(nt); (S/'audit-r2/vpr/t1_dropped.vpr.map').write_text(m)
