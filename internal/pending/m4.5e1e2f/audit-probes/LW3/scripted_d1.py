#!/usr/bin/env python3
"""LW3 audit, item 1(d) by scripted runs (the lint-owner's method): on d1's real text, a problem in ONE run's report on a line of `p_c__1`'s group (entry struct_2_C, which has no allocation) and
on a line of `p_p__0`'s group (entry struct_0_A), judged by lint47's `_lint_vpr_variants`.  usage (lane container): python3 build/audit-LW3/scripted_d1.py <file.vpr>"""
import sys
from unittest import mock
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_viper as lv
f = sys.argv[1]
text = open(f).read(); mp = open(f + ".map").read()
src = lv.split_source(text); decls = lv.declarations(src)
vs = lv._allocation_variants(src, decls)
print("variants", [sorted(v) for v in vs])
d = next(x for x in decls if x.kind == "method" and x.name == "f_fra__0")
for root in ("p_c__1", "p_p__0"):
    ln = next(n for n in range(d.line + 1, d.end_line + 1) if src.code[n - 1].strip().startswith("requires") and lv._receiver_of_line(src.code[n - 1]) == root)
    t = lv.witness_type_of(src, decls, lv.witness_global_types(src, decls), "f_fra__0", root)
    for i in range(len(vs)):
        problem = f"t.vpr:{ln}: scripted problem"
        reports = [[problem] if j == i else [] for j in range(len(vs))]
        with mock.patch.object(lv, "_lint_vpr_once", side_effect=reports):
            out = lv._lint_vpr_variants(text, mp, "t.vpr", "t.vpr.map")
        print(f"{root} (entry {t}) line {ln}: problem only in run {sorted(vs[i])} -> {'REFUSED' if out else 'cleared'}")
