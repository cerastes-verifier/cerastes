import re
def parse(il):
    recs={}; macros={}; cur=None; mode=None; rng=None
    lines=il.split("\n")
    i=0
    for l in lines:
        m=re.match(r"macro_invocation_record#(\d+)",l)
        if m: cur={}; recs[int(m.group(1))]=cur; mode="r"; continue
        m=re.match(r"file-scope macro@(\w+)",l)
        if m: cur={}; macros[m.group(1)]=cur; mode="m"; sect=None; continue
        if cur is None: continue
        if not l.strip(): cur=None; continue
        if mode=="r":
            m=re.match(r"(parent_macro_index|assoc_macro|start\.seq|start\.column):\s+(.*)",l)
            if m: cur[m.group(1)]=m.group(2)
        else:
            if re.match(r"replacement_text_range",l): sect="r"
            elif re.match(r"\S",l): sect=None if not l.startswith("text") else "t"
            m=re.match(r"\s+(start|end)\.(seq|column):\s+(\d+)",l)
            if m and sect=="r": cur[m.group(1)+"."+m.group(2)]=int(m.group(3))
            if l.startswith("text:"): cur["text"]=l.split('"',1)[1].rsplit('"',1)[0]
    R={}
    for k,r in recs.items():
        a=r.get("assoc_macro","NULL")
        if a.startswith("NULL"): continue
        mm=re.search(r"macro@(\w+)",a);
        R[k]=dict(p=int(r["parent_macro_index"].split()[0]),m=macros.get(mm.group(1),{}),s=(int(r["start.seq"]),int(r["start.column"])),n=a.split(": ")[-1].strip())
    return R
def flags(R):
    """tree, exempt (tree rule without ancestors), body (plus the argument-link test)"""
    def chain(k):
        out=[k]
        while R[out[-1]]["p"]>0: out.append(R[out[-1]]["p"])
        return out
    paste=lambda k:"##" in R[k]["m"].get("text","")
    f=[False]*3
    C={k:chain(k) for k in R}
    for k in R:
        if R[k]["n"]!="S": continue
        root=C[k][-1]
        P=[j for j in R if C[j][-1]==root and paste(j)]
        if P: f[0]=True
        Q=[j for j in P if j not in C[k]]
        if Q: f[1]=True
        arg=False
        for a,b in zip(C[k],C[k][1:]):
            m=R[b]["m"]
            if "start.seq" not in m or m["start.seq"]==0 or not ((m["start.seq"],m["start.column"])<=R[a]["s"]<=(m["end.seq"],m["end.column"])): arg=True
        if Q and arg: f[2]=True
    return f
def run(res):
    names=("tree","tree minus ancestors","and an argument link"); miss=[0]*3; extra=[0]*3; n=0; leaks=0; shown=0
    for fn,leak,rc,il,defs,u in res:
        if rc: continue
        n+=1; leaks+=leak; f=flags(parse(il))
        for i in range(3):
            if leak and not f[i]:
                miss[i]+=1
                if shown<6: shown+=1; print("MISS",names[i],fn,"\n   ","\n    ".join(defs),"\n    USE",u)
            if f[i] and not leak: extra[i]+=1
    print("accepted by the front end",n,"leaks",leaks)
    for i in range(3): print(names[i],": missed",miss[i],"; flagged without a leak",extra[i])
