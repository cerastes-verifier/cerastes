# silently accepted by EDG (no error on the condition itself) with another truth or value than clang or gcc
import json,glob,collections
for lang in ("c","cpp"):
    c=collections.Counter(); V=[]
    for fn in sorted(glob.glob(f"res-{lang}-*.jsonl")):
        for l in open(fn):
            r=json.loads(l); c["n"]+=1
            if r["edg_err"]: c["edg_flags"]+=1; continue
            c["edg_accepts"]+=1
            if r["u"]: c["edg_accepts_unsigned"]+=1
            if r["clang_err"] or r["gcc_err"]: c["accepted_compiler_rejects"]+=1; V.append(("rej",r)); continue
            if r["edg"][0]!=r["clang"][0] or r["edg"][0]!=r["gcc"][0]: c["TRUTH_DIFF"]+=1; V.append(("truth",r)); continue
            if "edg_val" in r:
                c["second_pass"]+=1
                if r["edg_val"] is None: c["edg_bit_pass_errored"]+=1; V.append(("nobits",r))
                elif r["edg_val"]!=r["clang_val"] or r["edg_val"]!=r["gcc_val"]: c["VALUE_DIFF"]+=1; V.append(("value",r))
            elif r["edg"]!=r["clang"] or r["edg"]!=r["gcc"]: c["eq_differs_no_pass2"]+=1; V.append(("eq",r))
    print(lang,dict(c))
    V.sort(key=lambda x:len(x[1]["t"]))
    for k,r in V[:30]: print("  ",k,r["t"],"| edg",r["edg"],r.get("edg_val"),"clang",r["clang"],r.get("clang_val"),r["clang_err"][:1],"gcc",r["gcc"],r.get("gcc_val"),r["gcc_err"][:1],r["f"])
