import json,re,random,collections,ppdiff
src=open("ppdiff.py").read()
src=src.replace("        lt, rt = a.t, b.t  # no parentheses: the grammar decides","        lt, rt = a.t, b.t\n        DROPPED.append(1)")
ns={"__file__":str(ppdiff.__file__),"__name__":"gen2","DROPPED":[]}
exec(compile(src,"gen2","exec"),ns)
def regen(lang,seed):
    r=random.Random(seed); ns["MACROS"].clear(); ns["make_macros"](r); out=[]
    for _ in range(100000):
        ns["PROFILE"][0]=r.choice(["edge","small","small"]); ns["DROPPED"].clear()
        e=ns["expr"](r, r.choice([1,2,3,4,4]), lang=="cpp"); out.append((e.t,bool(ns["DROPPED"])))
    return out

for lang in ("c","cpp"):
    none=[]; other=collections.Counter(); oex={}
    for s in (11,12,13):
        G=regen(lang,s)
        ppdiff.MACROS.clear(); ppdiff.make_macros(random.Random(s))
        bad={k for k,(t,v,u) in ppdiff.MACROS.items() if re.match(r'\(-[1-9]\d*(u|ull)\)',t)}
        for l in open(f"res-{lang}-{s}.jsonl"):
            r=json.loads(l)
            assert G[r["i"]][0]==r["t"]
            if G[r["i"]][1]: continue
            if "3656" not in r["edg_err"] or r["clang_err"] or r["gcc_err"] or r["clang"]!=r["gcc"]: continue
            if not (r["edg0"]==r["clang"] and ((r["edg0"][1]==1 and "edg0_val" not in r) or r.get("edg0_val")==r.get("clang_val"))): continue
            if r["f"]: continue
            if set(re.findall(r'C\d+',r["t"]))&bad: other["negated unsigned macro, -Nu (a wrap, my bookkeeping)"]+=1; continue
            r["seed"]=s; none.append(r)
    none.sort(key=lambda r:len(r["t"]))
    print("  no '<<' in text:",sum("<<" not in r["t"] for r in none), [r["t"] for r in none if "<<" not in r["t"]][:8])
    for s_ in (11,12,13):
        ms=[r for r in none if r["seed"]==s_ and re.fullmatch(r"C\d+ << \d+",r["t"])]
        ppdiff.MACROS.clear(); ppdiff.make_macros(random.Random(s_))
        print("  seed",s_,"Cn<<k with non-negative Cn:",sum(ppdiff.MACROS[r["t"].split()[0]][1]>=0 for r in ms),"of",len(ms))
    # classes
    def cls(r):
        t=r["t"]
        if re.search(r"<<|>>",t): return "has a shift"
        if re.search(r"'",t.replace("0x","").replace("'\\''","")) and re.search(r"(^|[^0-9A-Fa-f])'",t): return "has a character constant"
        if re.search(r"true|false|defined|__has",t): return "has true/false/defined"
        if re.search(r"(?<![<>=!])(<|>|==|!=|<=|>=)(?![<>=])|!|&&|\|\|| and | or |not ",t): return "has a comparison/logical"
        return "other"
    c=collections.Counter(cls(r) for r in none)
    print(lang,"real over-refusals with no 64-bit reason:",len(none),dict(c),dict(other))
    seen=collections.defaultdict(list)
    for r in none: seen[cls(r)].append(r["t"])
    for k,v in seen.items():
        print("  ",k); [print("      ",x) for x in v[:6]]
