import sys, os, re, collections
sys.path.insert(0, "scripts")
import lint_viper as L
roots = sys.argv[1:]
stat = collections.Counter(); ex = {}
for root in roots:
    for dp, dn, fn in os.walk(root):
        for f in fn:
            if not f.endswith(".vpr"):
                continue
            p = os.path.join(dp, f)
            text = open(p).read()
            src = L.split_source(text); decls = L.declarations(src)
            gbs = {m.group("name") for l in src.code if (m := L.GB_DECL_RE.match(l))}
            arrays = L.array_global_counts(src, decls)
            counts = L.struct_array_counts(src, decls)
            for d in decls:
                if d.kind != "method" or not d.has_body:
                    continue
                try:
                    out = L.bound_locals(src, d, decls, gbs, arrays, counts)
                except Exception as e:
                    stat["exc"] += 1; continue
                for x, (cs, why) in out.items():
                    if not why:
                        # root of the binding
                        for n in range(d.line + 1, d.end_line + 1):
                            m = L.LOCAL_ASSIGN_RE.match(src.code[n-1])
                            if m and m.group("lhs").strip() == x:
                                rhs = L.norm_viper(m.group("rhs"))
                                bm = L.BOUND_RHS_RE.match(rhs)
                                if bm:
                                    bt = L.block_term(bm.group("b"), gbs, {*L._formal_names(src, d), *(n2 for n2, _t in L.method_results(src, d))} | set(re.findall(r"[A-Za-z_]\w*", bm.group("b"))))
                                    kind = "gb" if bm.group("b").startswith("GB_") else ("member" if bm.group("b").startswith("member(") else "other")
                                    key = (kind, d.name.split("__")[0][:2], len(cs))
                                    stat[key] += 1; ex.setdefault(key, (p, d.name, x, rhs))
                                break
for k, v in sorted(stat.items(), key=str):
    print(k, v, ex.get(k))
