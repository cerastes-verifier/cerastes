import sys; sys.path.insert(0,sys.path[0])
from m import *
path=sys.argv[1]; b=Doc(path); assert not b.lint()
K=re.compile(r"PW_|pgw_|(?<![\w$'.])w_[a-z]+[0-9]*_[0-9]+|\blhs\b")
rows=[i for i,(t,_) in enumerate(b.r) if K.search(t)]
SUB=[("w_g0_","w_n0_"),("w_g0_","w_g1_"),("w_g1_","w_g0_"),("w_n0_","w_g0_"),("w_n1_","w_g1_"),("w_n1_","w_n0_"),("w_h_","w_p_"),("w_h_","w_c_"),("w_c_","w_h_"),("w_p_","w_h_"),("w_p_","w_c_"),(" && "," || "),(" || "," && "),(" == "," != "),(" != "," == "),(" <= "," < "),(" >= "," > "),("> none",">= none"),(" ==> "," || "),("write","wildcard"),("write","none"),("write","1/2"),("true","false"),("false","true"),("null","w_h_0"),("? 1 : 0","? 1 : 1"),("old[lhs]","old"),("pgw_","pg_"),("PW_","P_"),("e0","e1"),("e1","e0"),(", 0)",", 1)"),(" + "," - "),("(a)","(b)"),("(b)","(a)")]
seen=set(); n=0; acc=[]
def go(name,d):
    global n
    t=d.text()
    if t in seen: return
    seen.add(t); n+=1
    try: q=d.lint()
    except Exception as e: print("CRASH",name,repr(e)[:200],flush=True); return
    if not q:
        print("ACCEPT",name,flush=True)
for i in rows:
    t=b.r[i][0]; s=t.strip()[:110]
    if not t.rstrip().endswith("{") and t.strip() not in ("}",):
        go(f"{i+1} delete: {s}", b.copy().rm(i))
        d=b.copy(); d.r.insert(i,[d.r[i][0],list(d.r[i][1])]); go(f"{i+1} dup: {s}", d)
        d=b.copy(); d.r[i],d.r[i+1]=d.r[i+1],d.r[i]; go(f"{i+1} swap next: {s}  <>  {b.r[i+1][0].strip()[:60]}", d)
    for a,c in SUB:
        ks=[m.start() for m in re.finditer(re.escape(a),t)]
        for k in ([ks[0],ks[-1]] if len(ks)>1 else ks):
            d=b.copy(); d.r[i][0]=t[:k]+c+t[k+len(a):]; go(f"{i+1} {a!r}->{c!r}@{k}: {s}", d)
print("mutants",n)
