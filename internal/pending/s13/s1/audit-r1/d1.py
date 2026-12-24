import sys,re
from pathlib import Path
S=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1'); A=S/'base/vpr'; B=Path(sys.argv[1])
N=re.compile(r"^\s*if \(\(\(\(\(.+ != null\) && \(perm\(.+\) > none\)\) && .+\) && \(.+ != null\)\) && \(perm\(PL_",re.M)
same=diff=0; odd=[]; missing=[]; paysep=[]
R=re.compile(r"^\s*assert \(.+ != null\) ==> \(\(.+ != null\) ==> \(block_of\(.+\) != block_of\(",re.M)
for p in B.rglob('*.vpr'):
    q=A/p.relative_to(B); t=p.read_text(); n=bool(N.search(t))
    if R.search(t): paysep.append((p.name,n))
    if not q.exists(): missing.append((p.name,n)); continue
    if q.read_text()==t and Path(str(q)+'.map').read_text()==Path(str(p)+'.map').read_text(): same+=1; 
    else:
        diff+=1
        if not n: odd.append(str(p.relative_to(B)))
print('same',same,'differ',diff,'differ without a nested block',odd,'new',len(missing)); print('files with a payload separation row',len(paysep),'without nested block',[x for x in paysep if not x[1]]); print(sorted(paysep))
