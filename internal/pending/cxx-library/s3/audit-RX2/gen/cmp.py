# disagreements between compilers, and a static_assert file of what they agree on or not, for the front end
import json,sys,collections,os
G=os.path.dirname(os.path.abspath(__file__))
R=collections.defaultdict(dict)
for f in sys.argv[1:]:
    for x,c,o in json.load(open(f)): R[x][c]=o
nd=0
for x,d in R.items():
    if d.get("g16") and d.get("c21") and d["g16"]!=d["c21"]:
        for m in sorted(set(d["g16"])|set(d["c21"])):
            a,b=d["g16"].get(m),d["c21"].get(m)
            if a!=b: nd+=1; print("GNU-DIFF",x+"::"+m,a,b)
    if "g15" in d and d.get("g16") and d.get("g15") and d["g15"]!=d["g16"]:
        for m in sorted(set(d["g16"])|set(d["g15"])):
            a,b=d["g16"].get(m),d["g15"].get(m)
            if a!=b: print("G15-DIFF",x+"::"+m,a,b)
print("n compiled", {c:sum(1 for x in R if R[x].get(c) is not None) for c in ("g16","g15","c21","cxx")}, "one side only", sum(1 for d in R.values() if (d.get("g16") is None)!=(d.get("c21") is None)))
for c in ("g16","cxx"):
    k=0; out=open(G+"/edg_%s.cpp"%c,"w"); out.write('#include "%s/all.h"\n'%G)
    for x,d in R.items():
        for m,v in (d.get(c) or {}).items():
            if v is None or v<0: continue
            s=v//1000
            k+=1; out.write('static_assert(sizeof(std::pair<short, typename Id<%s>::type::%s>) == %d, "%s::%s %d");\n'%(x,m,s,x,m,s))
    out.close(); print(c,"asserts",k)
