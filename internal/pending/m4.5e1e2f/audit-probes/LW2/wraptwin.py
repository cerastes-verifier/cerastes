#!/usr/bin/env python3
"""LW2 item 1 (the 433 twin with a WRAPPED load): test_433's fixture real_srange_two_receivers with `f_two`'s row `requires p_p__0 != null` replaced by a row over p AND a Q pointer loaded
through a conditional, the form the encoder emits (`member(((c) ? X.v_ptr_struct_T : Y), k)`).  usage: python3 build/audit-LW2/wraptwin.py <lint scripts dir>"""
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, sys.argv[1])
import lint_viper as lv
rel = "scripts/testdata/part_e/real_srange_two_receivers"
text = open(rel + ".vpr").read(); mp = open(rel + ".vpr.map").read()
lines = text.split("\n")
k = next(i for i, l in enumerate(lines) if l == "  requires p_p__0 != null")
plain = "len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q, 1))"
wrapped = "len(member(((p_p__0 != null) ? loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q : null), 1))"
for name, row in (("plain p+Q (433 twin)", f"(len(member(p_p__0, 1)) == 3) && ({plain} == 2)"),
                  ("wrapped p+Q", f"(len(member(p_p__0, 1)) == 3) && ({wrapped} == 2)"),
                  ("wrapped Q at P's 3", f"{wrapped} == 3"),
                  ("wrapped Q at Q's 2", f"{wrapped} == 2")):
    t = list(lines); t[k] = f"  requires {row}"
    probs = lv.lint_vpr("\n".join(t), mp, "F", "F.map")
    print(f"{name}: {len(probs)} problems; loaded_types={sorted(lv.loaded_types(t[k])) if hasattr(lv, "loaded_types") else "n/a"}; " + (probs[0][:230] if probs else "CLEAN"))
