import json,glob,collections,re
for lang in ("c","cpp"):
    c=collections.Counter(); ex=collections.defaultdict(list); d=collections.Counter(); dex={}
    for fn in sorted(glob.glob(f"res-{lang}-*.jsonl")):
        for l in open(fn):
            r=json.loads(l); c["n"]+=1
            if r["clang_err"] or r["gcc_err"]:
                if not r["edg_err"]: c["EDG_accepts_compiler_rejects"]+=1
                continue
            if r["clang"]!=r["gcc"] or r.get("clang_val")!=r.get("gcc_val"):
                c["clang_gcc_differ"]+=1; d[tuple(r["f"])]+=1
                k=tuple(r["f"]); 
                if k not in dex or len(r["t"])<len(dex[k]["t"]): dex[k]=r
                if "badshift" not in r["f"]: c["differ_without_badshift"]+=1; ex["differ_nobad"].append(r)
                if not r["edg_err"]: c["differ_but_edg_accepts"]+=1; ex["differ_accept"].append(r)
                continue
            if "3656" in r["edg_err"]:
                c["flag3656_compilers_agree"]+=1
                if r["edg0_err"] and set(r["edg0_err"])-{"3656"}: c["over_other_error"]+=1
                same = r["edg0"]==r["clang"] and ((r["edg0"][1]==1 and "edg0_val" not in r) or r.get("edg0_val")==r.get("clang_val"))
                if same:
                    c["all_three_same"]+=1
                    f=r["f"]
                    g="ovf" if "ovf" in f else "badshift" if "badshift" in f else "wrap" if "wrap" in f else "conv" if "conv" in f else "div0" if "div0" in f else "none"
                    c["same_"+g]+=1; ex["same_"+g].append(r)
                else:
                    c["flag_values_differ"]+=1; ex["flag_values_differ"].append(r)
    print("=====",lang)
    for k,v in sorted(c.items()): print("  ",k,v)
    print("   differ groups", dict(d))
    for k,r in list(dex.items())[:6]: print("     differ",k,r["t"],"edg",r["edg0"],"clang",r["clang"],r.get("clang_val"),"gcc",r["gcc"],r.get("gcc_val"), "edg_err", r["edg_err"])
    for k,v in ex.items():
        v.sort(key=lambda r:len(r["t"]))
        print("  ==",k,len(v))
        for r in v[:10]: print("      ",r["t"],"| clang",r.get("clang_val"),r["clang"],"edg0",r.get("edg0_val"),r["edg0"],r["edg_err"],r["f"])
