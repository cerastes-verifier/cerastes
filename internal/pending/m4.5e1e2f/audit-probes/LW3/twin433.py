#!/usr/bin/env python3
"""LW3 audit, item 1(c): the test_433 twin row (one row over p and a loaded Q pointer) in real_srange_two_receivers, stated rightly and with each fact at the other type's count, judged by the base,
lint47 and weak1.  usage (lane container, /work/cerastes): python3 build/audit-LW3/twin433.py"""
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lintcmp
L = {n: lintcmp.load_lint(p, n) for n, p in (("base", "build/audit-LW/base"), ("lint47", "scripts"), ("weak1", "build/audit-LW3/weak1"))}
rel = "scripts/testdata/part_e/real_srange_two_receivers.vpr"
text, mp = lintcmp.read_pair(rel)
lines = text.split("\n")
k = next(i for i, l in enumerate(lines) if l == "  requires p_p__0 != null")
load = "len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q, 1))"
rows = {"twin (P 3, Q 2)": f"(len(member(p_p__0, 1)) == 3) && ({load} == 2)",
        "variant Q at 3": f"(len(member(p_p__0, 1)) == 3) && ({load} == 3)",
        "variant P at 2": f"(len(member(p_p__0, 1)) == 2) && ({load} == 2)",
        "both swapped (P 2, Q 3)": f"(len(member(p_p__0, 1)) == 2) && ({load} == 3)",
        "unmutated": None}
for name, row in rows.items():
    t = list(lines)
    if row is not None:
        t[k] = f"  requires {row}"
    tt = "\n".join(t)
    for ln, mod in L.items():
        probs = lintcmp.lint_text(mod, tt, mp, "T.vpr")
        print(f"{name:26s} {ln:7s} {len(probs)} problems" + ("" if not probs else " | " + " || ".join(p[:170] for p in probs[:2])))
