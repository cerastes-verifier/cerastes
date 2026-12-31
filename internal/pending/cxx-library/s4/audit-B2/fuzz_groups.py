# random conditional groups and include trees; oracle: g++-16 -E with a stub <cerastes.h>, with and without __CERASTES__
import random, subprocess, sys, os, re, concurrent.futures as cf, shutil
from collections import Counter
A=os.path.dirname(os.path.abspath(__file__)); S=os.path.dirname(A)
seed=int(sys.argv[1]); n=int(sys.argv[2]); rnd=random.Random(seed)
L="CERASTES_BUILT_WITH_LIBSTDCXX(16);"
def group(r,depth,heads):
    k=r.random()
    cer=["#ifdef __CERASTES__","#if defined(__CERASTES__)","#if __CERASTES__","#if defined __CER\\\nASTES__","%:ifdef /**/ __CERASTES__"]
    ncer=["#ifndef __CERASTES__","#if !defined(__CERASTES__)"]
    tr=["#if 1","#ifdef __linux__","#if __cplusplus >= 202002L","#ifndef NOPE"]
    fa=["#if 0","#ifdef NOPE"]
    opener=r.choice(cer if k<.22 else ncer if k<.4 else tr if k<.85 else fa)
    out=[opener]+body(r,depth+1,heads)
    if r.random()<.3: out+=[r.choice(["#elif defined(__CERASTES__)","#elif !defined(__CERASTES__)","#elif 1","#elif defined(NOPE)"])]+body(r,depth+1,heads)
    if r.random()<.35: out+=["#else"]+body(r,depth+1,heads)
    return out+["#endif"]
def body(r,depth,heads):
    out=[]
    for _ in range(r.randint(1,3 if depth else 4)):
        x=r.random()
        if x<.32 and depth<3: out+=group(r,depth,heads)
        elif x<.62 and heads: out.append('#include "%s"'%r.choice(heads))
        elif x<.80: out.append(L)
        else: out.append(r.choice(["","/* a\n b */","// c","static_assert(true);"]))
    return out
def places(d,f,defs):
    p=subprocess.run(["g++-16","-std=c++20","-E","-I",A+"/stub",*defs,f],capture_output=True,text=True,cwd=d)
    if p.returncode: return None
    cur=None; line=0; s=set()
    for t in p.stdout.split("\n"):
        m=re.match(r'# (\d+) "([^"]*)"',t)
        if m: line=int(m[1]); cur=os.path.basename(m[2]); continue
        if "MARK" in t: s.add((cur,line))
        line+=1
    return s
def one(k):
    r=random.Random(seeds[k]); d=f"{A}/fz/s{seed}_{k}"; os.makedirs(d,exist_ok=True)
    heads=[]
    for h in range(r.randint(1,4)):
        b=body(r,1,heads); g=r.random(); nm=f"h{h}.h"
        if g<.35: b=[f"#ifndef G{h}",f"#define G{h}"]+b+["#endif"]
        elif g<.6: b=["#pragma once"]+b
        open(f"{d}/{nm}","w").write("\n".join(b)+"\n"); heads.append(nm)
    b=body(r,0,heads)
    open(f"{d}/m.cpp","w").write("#include <cerastes.h>\n#include <cstddef>\n"+"\n".join(b)+"\nint main() { return 0; }\n")
    res={}
    for v in ("b1","b2"):
        p=subprocess.run([f"{S}/frozen/{v}/cerastes","verify","--cerastes_verify_selftest=silicon_timeout","m.cpp"],capture_output=True,text=True,cwd=d,timeout=100)
        o=p.stdout+p.stderr
        res[v]=("OK" if "did not finish" in o else "CMR" if "config_macro_read" in o else "ERR", o)
    cer=places(d,"m.cpp",["-D__CERASTES__=1"]); bld=places(d,"m.cpp",[])
    return k,d,res,cer,bld
seeds=[rnd.random() for _ in range(n)]
c=Counter()
with cf.ThreadPoolExecutor(8) as ex:
    for k,d,res,cer,bld in ex.map(one,range(n)):
        s1,s2=res["b1"][0],res["b2"][0]
        if not cer or bld is None: c[("no line read by cerastes",s2)]+=1; shutil.rmtree(d); continue
        lost=cer-bld
        key=(s1,s2,"build misses a line" if lost else "build reads all")
        c[key]+=1; keep=False
        if s2=="OK" and lost: print("HOLE",d,lost); keep=True
        if s2=="OK" and s1!="OK": print("LOOSER",d); keep=True
        if s1=="OK" and s2!="OK" and not lost and c[key]<=4: print("OVER-REFUSAL",d,re.findall(r"record 0083 item 6|line \d+ of \S+\)",res["b2"][1])[:2]); keep=True
        m=[x for x in res["b2"][1].splitlines() if "no compiler of your build reads" in x]
        if m:
            bad=0
            for x in m:
                w=re.match(r'"([^"]+)", line (\d+)',x)
                if w and (os.path.basename(w[1]),int(w[2])) in bld: bad+=1
            if bad: c["text: 'no compiler reads the line', but g++ reads it"]+=1; keep=keep or c["text: 'no compiler reads the line', but g++ reads it"]<=2; 
            if bad and c["text: 'no compiler reads the line', but g++ reads it"]<=2: print("FALSE TEXT",d)
        if not keep: shutil.rmtree(d)
for k,v in sorted(c.items(),key=str): print(v,k)
