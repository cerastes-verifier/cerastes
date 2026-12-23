import json, sys, collections
for fn in sys.argv[1:]:
    R=[json.loads(l) for l in open(fn)]
    c=collections.Counter(); ex=collections.defaultdict(list)
    for r in R:
        c["total"]+=1
        e=r["edg_err"]; ce=r["clang_err"]; ge=r["gcc_err"]
        if e:
            c["edg_error"]+=1
            for x in e: c["edg_error_#"+x]+=1
        else:
            c["edg_accepts"]+=1
            if ce: c["edg_accepts_clang_rejects"]+=1; ex["edg_accepts_clang_rejects"].append(r)
            if ge: c["edg_accepts_gcc_rejects"]+=1; ex["edg_accepts_gcc_rejects"].append(r)
            for t,err in (("clang",ce),("gcc",ge)):
                if err: continue
                if "edg_val" in r:
                    if r["edg_val"]!=r[t+"_val"]: c["VALUE_DIFF_"+t]+=1; ex["VALUE_DIFF_"+t].append(r)
                    if r["edg"][2]!=r[t][2]: c["SIGN_DIFF_"+t]+=1; ex["SIGN_DIFF_"+t].append(r)
                    if r["edg"][0]!=r[t][0]: c["TRUTH_DIFF_"+t]+=1; ex["TRUTH_DIFF_"+t].append(r)
                elif r["edg"]!=r[t]: c["BITS_DIFF_NO_PASS2"]+=1
        if not ce and not ge:
            v_c=r.get("clang_val"); v_g=r.get("gcc_val")
            if r["clang"]!=r["gcc"] or (v_c!=v_g): c["clang_gcc_differ"]+=1; ex["clang_gcc_differ"].append(r)
        if ce or ge:
            c["a_compiler_rejects"]+=1
    print(fn); 
    for k in sorted(c): print("   ",k,c[k])
    for k,v in ex.items():
        v.sort(key=lambda r:len(r["t"]))
        print("  ==",k,len(v))
        for r in v[:6]: print("     ", r["t"], "| py", r["py"], "u" if r["u"] else "s", r["f"], "| edg", r["edg"], r.get("edg_val"), "clang", r["clang"], r.get("clang_val"), r["clang_err"][:1], "gcc", r["gcc"], r.get("gcc_val"), r["gcc_err"][:1])
