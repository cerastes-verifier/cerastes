#!/usr/bin/env python3
"""LW3 audit: pergroup.py over corpora in parallel.  For every file with two or more allocation variants: every (method, receiver) group that some run reports, with the witness entry's
type, its run (own) and the per-run counts.  Tags: PIN (the own run reports, another is silent: lint47 refuses where 'any run clears' would not), OTHERONLY (only non-own runs report: cleared by
the own run).  usage: python3 build/audit-LW3/pergroup_par.py <jobs> <dir or file>..."""
import sys, re, multiprocessing
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_viper as lv, lintcmp
def job(f):
    text, mt = lintcmp.read_pair(f)
    src = lv.split_source(text); decls = lv.declarations(src)
    vs = lv._allocation_variants(src, decls)
    if len(vs) < 2:
        return f, 1, []
    gb = lv.witness_global_types(src, decls)
    runs = []
    for v in vs:
        lv._ONLY_ALLOC = v
        runs.append(lv._lint_vpr_once(text, mt, f, f + ".map"))
        lv._ONLY_ALLOC = None
    pre = re.compile(re.escape(f) + r":([0-9]+): ")
    def grp(ln):
        dn = next((d.name for d in decls if d.line <= ln <= (d.end_line or d.line)), "")
        return dn, lv._receiver_of_line(src.code[ln - 1]) if 1 <= ln <= len(src.code) else ""
    per = []
    for r in runs:
        d = {}
        for x in r:
            m = pre.match(x)
            d.setdefault(grp(int(m.group(1))) if m else ("", "<no line>"), []).append(x)
        per.append(d)
    out = []
    for g in sorted({g for d in per for g in d}):
        t = lv.witness_type_of(src, decls, gb, g[0], g[1])
        own = [i for i, v in enumerate(vs) if t is not None and t in v]
        cnt = [len(d.get(g, [])) for d in per]
        tag = "NOENTRY" if not own else ("PIN" if all(cnt[i] > 0 for i in own) and any(c == 0 for c in cnt) else ("OTHERONLY" if all(cnt[i] == 0 for i in own) else "ALL"))
        ex = ""
        if tag == "PIN":
            ex = " | " + " || ".join(x[len(f) + 1:][:200] for i in own for x in per[i][g][:3])
        out.append(f"  {tag} {g[0]} / {g[1][:80]} entry={t} own={own} counts={cnt}{ex}")
    return f, len(vs), out
if __name__ == "__main__":
    files = []
    for c in sys.argv[2:]:
        files += lintcmp.corpus_files(c)
    multi = 0
    with multiprocessing.Pool(int(sys.argv[1])) as pool:
        for f, nv, out in pool.imap_unordered(job, files, chunksize=2):
            if nv > 1:
                multi += 1
                print(f"== {f}: {nv} variants")
                print("\n".join(out))
    print(f"files {len(files)}, with two or more variants {multi}")
