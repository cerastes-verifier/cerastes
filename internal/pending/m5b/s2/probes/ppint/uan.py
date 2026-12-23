import json,collections
for lang in ("c","cpp"):
    c=collections.Counter(); ex=[]
    for l in open(f"u-{lang}.jsonl"):
        r=json.loads(l)
        if not any(k in r["t"] for k in ("u'","U'","u8'")): continue
        c["with a u/U/u8 constant"]+=1
        if r["edg_err"]: c["flagged"]+=1; continue
        c["accepted"]+=1
        if r["clang_err"] or r["gcc_err"]: c["accepted_compiler_rejects"]+=1; ex.append(r); continue
        bad = r["edg"][0]!=r["clang"][0] or r["edg"][0]!=r["gcc"][0] or ("edg_val" in r and not (r["edg_val"]==r["clang_val"]==r["gcc_val"])) or ("edg_val" not in r and (r["edg"]!=r["clang"] or r["edg"]!=r["gcc"]))
        if bad:
            c["DIFF"]+=1
            if r["clang"]!=r["gcc"]: c["DIFF_clang_gcc_differ"]+=1
            ex.append(r)
    ex.sort(key=lambda r:len(r["t"]))
    print(lang,dict(c))
    for r in ex[:12]: print("    ",r["t"],"| edg",r["edg"],r.get("edg_val"),"clang",r["clang"],r.get("clang_val"),"gcc",r["gcc"],r.get("gcc_val"))
