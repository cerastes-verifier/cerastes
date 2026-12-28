import re,sys,subprocess,concurrent.futures as cf,ast
A=sys.argv[1]; files=[l.strip() for l in open(sys.argv[2]) if l.strip()]; F="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/frozen/"
args={}
for x in ("c","cpp"):
    l=[l for l in open(f"{A}/st.{x}",errors="replace") if "cerastes_preprocess" in l and "annotated" in l][0]
    a=ast.literal_eval(l[l.index('["/proc'):l.index('"], [')+2]); args[x]=a[1:-1]
def run(b,f,r):
    x="cpp" if f.endswith(".cpp") else "c"; a=list(args[x]); a[1]=r
    p=subprocess.run([F+b+"/cerastes",*a,f],capture_output=True,timeout=300); return p.returncode,p.stdout,p.stderr
def one(f):
    out=[]
    for r in ("annotated","erased"):
        u,j=run("u2",f,r),run("join1",f,r); out.append(u==j)
    return f,out,len(j[1])
n=bad=0; tot=0
with cf.ThreadPoolExecutor(4) as ex:
    for f,o,l in ex.map(one,files):
        n+=1; tot+=l
        if not all(o): bad+=1; print("PPDIFF",f,o)
print(n,"files",bad,"differ",tot,"bytes")
