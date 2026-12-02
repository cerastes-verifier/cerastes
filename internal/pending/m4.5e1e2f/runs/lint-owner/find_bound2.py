import sys, os, re, collections
sys.path.insert(0, "scripts")
import lint_viper as L
res = []
witn = collections.Counter()
for root in sys.argv[1:]:
    for dp, dn, fn in os.walk(root):
        for f in fn:
            if not f.endswith(".vpr"):
                continue
            p = os.path.join(dp, f)
            text = open(p).read()
            src = L.split_source(text); decls = L.declarations(src)
            counts = L.struct_array_counts(src, decls)
            gbs = {m.group("name") for l in src.code if (m := L.GB_DECL_RE.match(l))}
            gt = L.witness_global_types(src, decls)
            for d in decls:
                if d.kind != "method" or not d.has_body or not d.name.startswith(("f_", "pf_")):
                    continue
                forms = {*L._formal_names(src, d), *(n for n, _t in L.method_results(src, d))}
                ents = dict(L.witness_entries(src, d))
                for n in range(d.line + 1, d.end_line + 1):
                    m = L.LOCAL_ASSIGN_RE.match(src.code[n-1])
                    if not m: continue
                    rhs = L.norm_viper(m.group("rhs"))
                    bm = L.BOUND_RHS_RE.match(rhs)
                    if not bm or bm.group("j") != "0": continue
                    bt = L.block_term(bm.group("b"), gbs, forms)
                    if not bt or bt[0] != "member": continue
                    r = bt[1]
                    t = ents.get(r) or (gt.get(re.sub(r"loc\((GB_\w+)\(\),0\)", r"\1", r)) if r.startswith("loc(GB") else None)
                    if t is None:
                        witn["noentry"] += 1; continue
                    witn["witnessed"] += 1
                    mine = counts.get(t, {}).get(bt[2])
                    others = {tt: c[bt[2]] for tt, c in counts.items() if tt != t and bt[2] in c and c[bt[2]] != mine}
                    xx=m.group('lhs').strip()
                    nrows=sum(1 for q in range(d.line+1,d.end_line+1) if f'block_of({xx})' in src.code[q-1] and 'forall' in src.code[q-1] and re.search(r'\(?0 <= k\)? && \(?k <', src.code[q-1]) and '==> acc(' not in src.code[q-1] and src.code[q-1].lstrip().startswith('assert'))
                    if nrows:
                        res.append((p, d.name, xx, r, t, bt[2], mine, others, nrows))
print(witn)
for r in res:
    print(r[0].split('/')[-1], r[1], r[2], r[3], r[4], r[5], r[6], len(L.struct_alloc_types(L.declarations(L.split_source(open(r[0]).read())))), r[8])
print(len(res))
