import sys,re,subprocess,os,concurrent.futures as cf,collections
B="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7/frozen/cp/cerastes"
I="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7/cp-wt/include"
base,mode,prag,tag=sys.argv[1:5]
src=open(base).read()
ext=os.path.splitext(base)[1]
pos=[]; off=0
for line in src.splitlines(True):
    if not line.lstrip().startswith('#'):
        for m in re.finditer(r'"[^"]*"|\w+|::|->|\+\+|--|&&|\|\||[<>=!]=|\[\[|\]\]|\S',line): pos.append(off+m.start())
    off+=len(line)
pos.append(len(src))
d=f"out_{tag}"; os.makedirs(d,exist_ok=True)
def one(p):
    f=f"{d}/p{p:05d}{ext}"
    open(f,"w").write(src[:p]+"\n"+prag+"\n"+src[p:])
    r=subprocess.run(["timeout","60",B,"verify",f,"--std="+mode,"--cerastes_verify_selftest=silicon_timeout"],capture_output=True,text=True,errors="replace")
    t=r.stdout+r.stderr
    acc = r.returncode==3 and "within 0 seconds" in t
    e=next((l for l in t.splitlines() if "error" in l),"")
    m=re.search(r"error #(\S+?):",e)
    haspos=bool(re.search(r'line \d+',e)) 
    if r.returncode==2 and haspos: os.remove(f)
    return p,r.returncode,acc,(m.group(1) if m else e[:80]),haspos
with cf.ThreadPoolExecutor(8) as ex: res=list(ex.map(one,pos))
print(base,mode,prag,"positions",len(pos),collections.Counter((r[1],"ACC" if r[2] else "",r[3],"pos" if r[4] else "NOPOS") for r in res))
for r in res:
    if r[1]!=2 or not r[4]: print("  !!",r, repr(src[max(0,r[0]-30):r[0]]),"^",repr(src[r[0]:r[0]+20]))
