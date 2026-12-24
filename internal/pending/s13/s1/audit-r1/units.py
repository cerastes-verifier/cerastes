import sys; sys.argv=['x']; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r1')
from cmp import NEW,LM,S
from pathlib import Path
import re,time
t0=time.time(); files=[Path(l.strip()) for l in open(S/'audit-r1/pl-files.txt') if '.c23.vpr' in l]; todo=[]
for p in files:
    ls=p.read_text().split('\n'); ms=LM.list_unit_mutants(ls,LM.methods_of(ls))
    if ms: todo.append((len(ls),p,ls,ms))
todo.sort(key=lambda x:x[0]); print(len(files),'c23 list files;',len(todo),'with a clause of two roots;',sum(len(x[3]) for x in todo),'mutants',flush=True)
n=0; acc=[]; done=0
for _l,p,ls,ms in todo:
    mt=Path(str(p)+'.map').read_text()
    for m in ms:
        a,b=LM.apply(ls,mt,m); src=a; n+=1
        if not NEW._lint_vpr_variants(a,b,'F','F.map'): acc.append((p.name,m.line,m.desc,ls[m.line-1].split()[0]))
    done+=1
    if time.time()-t0>900: break
print(done,'files,',n,'mutants, accepted',len(acc),acc[:20],int(time.time()-t0),'s')
