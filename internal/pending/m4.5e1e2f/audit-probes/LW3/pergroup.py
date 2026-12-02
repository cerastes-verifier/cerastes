#!/usr/bin/env python3
"""LW3 audit: per allocation variant's run (lint47's _lint_vpr_once), the problem count of every (method, receiver) group, the witness entry's type and its run (`own`), and a flag
PIN where the own run reports a problem in the group and another run reports none (the only case where lint47's combine differs from 'any run clears').
usage: python3 build/audit-LW3/pergroup.py <lint scripts dir> <file.vpr>...   (ONLY=PIN prints only files with a PIN group)"""
import sys, re, os
sys.dont_write_bytecode = True
sys.path.insert(0, sys.argv[1])
import lint_viper as lv
only = os.environ.get("ONLY")
for f in sys.argv[2:]:
    text = open(f).read()
    try:
        mt = open(f + ".map").read()
    except OSError:
        mt = None
    src = lv.split_source(text); decls = lv.declarations(src)
    vs = lv._allocation_variants(src, decls)
    if len(vs) < 2:
        if not only:
            print(f"== {f}: 1 variant")
        continue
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
    gs = sorted({g for d in per for g in d})
    out = []
    for g in gs:
        t = lv.witness_type_of(src, decls, gb, g[0], g[1])
        own = [i for i, v in enumerate(vs) if t is not None and t in v]
        cnt = [len(d.get(g, [])) for d in per]
        pin = bool(own) and all(cnt[i] > 0 for i in own) and any(c == 0 for c in cnt)
        out.append(f"  {'PIN ' if pin else ''}{g[0]} / {g[1][:70]} entry={t} own={own} counts={cnt}")
        if pin:
            for i in own:
                for x in per[i][g][:4]:
                    out.append(f"      own-run: {x[len(f)+1:][:240]}")
    if only and not any(l.startswith("  PIN") for l in out):
        continue
    print(f"== {f}: {len(vs)} variants {[sorted(v) for v in vs]}; total per run {[len(r) for r in runs]}")
    print("\n".join(out))
