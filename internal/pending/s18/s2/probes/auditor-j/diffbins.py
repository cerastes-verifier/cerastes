# diffbins.py <listfile> <cwd>: u2 against join1, raw verdict text through the hook, both modes; and the annotated preprocessor output
import sys,subprocess,concurrent.futures as cf,re
from collections import Counter
F="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/frozen/"
files=[l.strip() for l in open(sys.argv[1]) if l.strip()]; cwd=sys.argv[2]
def v(b,f,m):
    p=subprocess.run([F+b+"/cerastes","verify",f,"--std="+m,"--cerastes_verify_selftest=silicon_timeout"],cwd=cwd,capture_output=True,text=True,errors="replace",timeout=600)
    t=re.sub(r"/tmp/[^\s\"]*","TMP",p.stderr)
    k="ACC" if p.returncode==3 and "did not finish within 0" in t else str(p.returncode)
    return k,t
def one(a):
    f,m=a
    x=v("u2",f,m); y=v("join1",f,m)
    return f,m,x,y
runs=[]
for f in files:
    if f.endswith(".cpp"): runs.append((f,"c++20"))
    elif f.endswith(".c"): runs+= [(f,"c23"),(f,"c++20")]
C=Counter()
with cf.ThreadPoolExecutor(int(sys.argv[3]) if len(sys.argv)>3 else 5) as ex:
    for f,m,x,y in ex.map(one,runs):
        C[(x[0],y[0],"same" if x[1]==y[1] else "text")]+=1
        if x[0]!=y[0] or x[1]!=y[1]:
            g=lambda t:[l[:260] for l in t.splitlines() if "error" in l][:2]
            print("DIFF",f,m,x[0],y[0],"\n   u2   :",g(x[1]),"\n   join1:",g(y[1]))
print(C)
