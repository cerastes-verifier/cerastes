import random,re,subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
T=sys.argv[1]; N=int(sys.argv[2]); seed=int(sys.argv[3])
cmd=open(T+"/cmd.txt").read().split("\n")[:-1]
def gen(r):
    fixed=["#define G(a, b) a ## b","#define H(a) 3 ## a","#define K(a, b) a b ## 0"]
    kinds={"G":2,"H":1,"K":2}
    names=["M%d"%i for i in range(r.randint(3,6))]
    for n in names: kinds[n]=r.choice([0,1,1,2])
    L=list(fixed)
    pool=names+names+["G","G","H","K"]
    def item(ps,depth):
        c=r.random()
        if ps and c<.42: return r.choice(ps)
        if c<(.5 if ps else .4): return "S"
        if c<.55: return str(r.randint(1,9))
        n=r.choice(pool)
        if kinds[n]==0 or r.random()<.1: return n
        if depth>3: return "7"
        return n+"("+", ".join(item(ps,depth+1) for _ in range(kinds[n]))+(")" if r.random()<.94 else "")
    for n in names:
        ps=["x","y"][:kinds[n]]
        if ps and r.random()<.25: body="1"+" ## "+r.choice(ps)+" "+item(ps,1)
        else: body=" ".join(item(ps,0) for _ in range(r.choice([1,1,1,2])))
        L.append("#define "+n+("("+", ".join(ps)+")" if ps else "")+" "+body)
    uses=[item([],0)+r.choice(["","",""," (S, 0)"," 0)"," S)"," (S)"," , 0)"]) for _ in range(8)]
    return L,uses
def expand(defs,use,sv):
    p=subprocess.run(["gcc-16","-std=c23","-E","-P","-x","c","-"],input="#define S "+sv+"\n"+"\n".join(defs)+"\n@@ "+use+"\n",capture_output=True,text=True)
    if p.returncode: return None
    return p.stdout.split("@@",1)[1].split()
def tok(s): return re.findall(r"\w+|[^\w\s]"," ".join(s))
def one(k):
    r=random.Random(seed*100000+k); defs,uses=gen(r); out=[]
    for j,u in enumerate(uses):
        a=expand(defs,u,"111"); b=expand(defs,u,"222")
        if a is None or b is None: continue
        ja="".join(a); d=0; bad=False
        for ch in ja:
            d+=(ch=="(")-(ch==")"); bad=bad or d<0
        if d or bad: continue
        leak=[("222" if t=="111" else t) for t in tok(a)]!=tok(b)
        fn="%s/fz/%d_%d_%d.c"%(T,seed,k,j)
        text='#include "s.h"\n'+"\n".join(defs)+"\nint before;\n#pragma once\n"
        open(fn,"w").write('#include "s.h"\n'+"\n".join(defs)+"\n[[zz::yy(\n"+u+"\n)]] int q;\n")
        p=subprocess.run([cmd[0],*cmd[1:],"--il_display",fn],capture_output=True,text=True)
        out.append((fn,leak,p.returncode,p.stdout if p.returncode==0 else p.stderr,defs,u))
    return out
open(T+"/fz/s.h","w").write("#define S 111\n")
if __name__=="__main__":
    with ThreadPoolExecutor(6) as ex: res=[x for o in ex.map(one,range(N)) for x in o]
    print(len(res),"uses; leaks",sum(x[1] for x in res),"; rc",{c:sum(x[2]==c for x in res) for c in {x[2] for x in res}})
    import analyse; analyse.run(res)
