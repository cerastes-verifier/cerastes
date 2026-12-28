# the two raw readings WITH -E (what TwoReadings::start adds), base against tip; nothing kept but hashes and differing outputs
import sys,re,os,subprocess,hashlib,concurrent.futures,collections,time
from pathlib import Path
S=Path(sys.argv[1]); OUT=Path(sys.argv[2]); J=int(sys.argv[3]); step=int(sys.argv[4]); off=int(sys.argv[5])
F="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork"; W=str(S.parents[2])
def norm(b,side):
    t=b.decode('utf-8','surrogateescape')
    for x in (f"{S}/{side}-wt/third_party",F,f"{S}/{side}-wt",f"{S}/frozen/{side}",f"{W}/third_party",W): t=t.replace(x,"@3" if x.endswith("third_party") else "@")
    return t
names=sorted(p.name for p in (S/"step0/base/readings").iterdir() if p.name.startswith(("annotated__","erased__")))[off::step]
def one(n):
    r=[]
    for side in("base","tip"):
        with open(S/f"step0/{side}/readings"/n,errors="surrogateescape") as h: cmd=h.readline()[2:].rstrip("\n").split(" ")
        cmd=cmd[:-1]+["-E",cmd[-1]]
        p=subprocess.run(cmd,cwd=S/f"{side}-wt",stdin=subprocess.DEVNULL,capture_output=True,timeout=300)
        r.append((p.returncode,norm(p.stdout,side),norm(p.stderr,side)))
    same=r[0]==r[1] 
    ws=lambda x:(x[0],x[1],re.sub(r"\s+","",x[2]))
    if not same: same = ws(r[0])==ws(r[1])
    if not same:
        for s,x in zip(("base","tip"),r): (OUT/f"{s}__{n}").write_text(f"exit {x[0]}\n{x[1]}\n---stderr---\n{x[2]}",errors="surrogateescape")
    return n,same,r[0][0],r[1][0],len(r[1][1])
OUT.mkdir(parents=True,exist_ok=True); t=time.time(); c=collections.Counter(); d=[]; empty=0
with concurrent.futures.ThreadPoolExecutor(J) as ex:
    for n,same,a,b,l in ex.map(one,names):
        c[(n.split("__")[0],a,b,"same" if same else "DIFFER")]+=1; empty+= l==0
        if not same: d.append(n); print("DIFFER",n,flush=True)
print(len(names),"readings",dict(c),"empty stdout at tip",empty,"seconds",int(time.time()-t))
