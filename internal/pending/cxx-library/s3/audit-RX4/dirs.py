import re,os
fs=[]
for r in ["/usr/include/c++","/usr/include/x86_64-linux-gnu/c++","/usr/lib/llvm-21/include/c++/v1"]:
    for d,_,n in os.walk(r): fs+=[os.path.join(d,x) for x in n]
for p in fs:
    s=open(p,errors="replace").read()
    if "using namespace" not in s: continue
    s=re.sub(r"//[^\n]*|/\*.*?\*/",lambda m:"\n"*m.group().count("\n"),s,flags=re.S); s=re.sub(r"\\\n"," ",s); s=re.sub(r"^\s*#[^\n]*","",s,flags=re.M); s=re.sub(r'"(\\.|[^"\\\n])*"','""',s)
    st=[];pend=""
    for m in re.finditer(r"[{};]|[^{};]+",s):
        t=m.group()
        if t=="{":
            h=re.search(r"namespace\s*([\w:]*)\s*(\w+\(.*\))?\s*$",pend); st.append(h.group(1) or "?" if h else "#"); pend=""
        elif t=="}":
            st and st.pop(); pend=""
        elif t==";":
            if "using namespace" in pend and "#" not in st: print(p.replace("/usr/include/",""),s[:m.start()].count("\n")+1,"/".join(st)," ".join(pend.split())[-60:])
            pend=""
        else: pend+=t
