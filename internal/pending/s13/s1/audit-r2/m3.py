# item 2: (a) every file with a list predicate: NEW's problems (false alarms); (b) list-unit-dropped mutants, NEW and Commit 1
import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
sys.path.insert(0,str(S/'v3-wt/scripts'))
import lint_mutate as lm
part,parts,root=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3]
R=S/root/'vpr'
fs=sorted(p for p in R.rglob('*.vpr'))
out=open(S/f'audit-r2/mut/m3.{root}.{part}.jsonl','w'); n=0
sel=[]
for i,p in enumerate(fs):
    t=p.read_text()
    if not re.search(r'^predicate PL_',t,re.M): continue
    sel.append((p,t))
print(len(fs),'files',len(sel),'with a list predicate',flush=True)
for p,t in sel[part::parts]:
    m=Path(str(p)+'.map').read_text(); r=L(NEW,t,m); d=dict(f=str(p.relative_to(R)),clean=len(r),first=r[:1])
    if '.c23.' in p.name and 'acc(PL_' in t:
        ls=t.split('\n')
        try: meths=lm.methods(ls) if hasattr(lm,'methods') else None
        except Exception as x: meths=None
        ms=lm.generate(ls,frozenset({'list-unit-dropped'}),'contracts',m)
        acc=[];bacc=0
        for mm in ms:
            mt,mp=lm.apply(ls,m,mm); a=L(NEW,mt,mp); 
            if not a: acc.append([mm.line,mm.desc])
            if not a or len(re.findall(r'^predicate PL_',t,re.M))>1: bacc+=not L(BASE,mt,mp)
        d.update(npl=len(re.findall(r'^predicate PL_',t,re.M)),mut=len(ms),acc=acc,bacc=bacc)
    out.write(json.dumps(d)+'\n'); out.flush()
print('DONE')
