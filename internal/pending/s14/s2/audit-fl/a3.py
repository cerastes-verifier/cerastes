import sys; sys.path.insert(0,sys.path[0])
from m import *
O="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-fl/o/"
k=Doc(O+"p8_twoguards.vpr"); assert not k.lint()
G=r"(?:w_[gn]\d_0|e\d)"
def T(name,f):
    d=k.copy(); n=f(d); q=d.lint(); print(("ACCEPT " if not q else "refuse ")+name, n, "" if not q else q[0][:300])
def nest(d):
    c=0
    for r in d.r:
        t=re.sub(rf"\(\(({G}) \|\| ({G})\) \|\| (\(!\(.*?\)\)\))\)", r"(\1 || (\2 || \3))", r[0]); c+= t!=r[0]; r[0]=t
    return c
T("right-nested guard in every occurrence", nest)
def nest1(d):
    for r in d.r:
        t=re.sub(rf"\(\(({G}) \|\| ({G})\) \|\| (\(!\(.*?\)\)\))\)", r"(\1 || (\2 || \3))", r[0])
        if t!=r[0]: r[0]=t; return 1
T("right-nested guard in one occurrence", nest1)
