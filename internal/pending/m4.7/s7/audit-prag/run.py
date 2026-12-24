#!/usr/bin/env python3
# usage: run.py [-j N] [--modes c23,c++20] files...   accepted = exit 3 with the zero-timeout message
import subprocess,sys,concurrent.futures as cf,re
B="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7/frozen/cp/cerastes"
M="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7/tools/memrun"
def one(f,mode,extra=()):
    r=subprocess.run([M,"timeout","120",B,"verify",f,"--std="+mode,"--cerastes_verify_selftest=silicon_timeout",*extra],capture_output=True,text=True,errors="replace")
    t=r.stdout+r.stderr
    if r.returncode==3 and "within 0 seconds" in t: v="ACCEPTED"
    elif r.returncode==2: v="refused"
    else: v="rc%d"%r.returncode
    errs=[l for l in t.splitlines() if re.search(r"error",l) and "detected in" not in l]
    warn=[l for l in t.splitlines() if re.search(r"warning",l)]
    return f,mode,v,errs[:3],warn[:2]
if __name__=="__main__":
    a=sys.argv[1:]; j=3; modes=None; extra=[]
    fs=[]
    i=0
    while i<len(a):
        if a[i]=="-j": j=int(a[i+1]); i+=2; continue
        if a[i]=="--modes": modes=a[i+1].split(","); i+=2; continue
        if a[i].startswith("-"): extra.append(a[i]); i+=1; continue
        fs.append(a[i]); i+=1
    jobs=[]
    for f in fs:
        ms=modes or (["c++20"] if f.endswith(".cpp") else ["c23","c++20"])
        jobs+= [(f,m,extra) for m in ms]
    with cf.ThreadPoolExecutor(j) as ex:
        for f,m,v,e,w in ex.map(lambda x: one(*x),jobs):
            print(f"{f.split('/')[-1]:34} {m:6} {v:9}", " | ".join(x.split('/')[-1][:230] for x in e) or ("W: "+" | ".join(x.split('/')[-1][:160] for x in w) if w else ""))
