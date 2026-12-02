#!/usr/bin/env python3
"""LW2 item 2: write y3's two-edit mutants as files (the first auditor's mkhole.py, on y3_matrix_beside.c23): M1 (f_fa__0's p_p__0 rows restated 2 -> 3, entry intact), M2 (the same with
the entry dropped), M0 (entry dropped only).  usage (lane audit container, /work/cerastes): python3 build/audit-LW2/mkhole3.py"""
import sys, re
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_mutate as lm
src = "build/audit-LW2/y3/out/y3_matrix_beside.c23.vpr"
lines = open(src).read().split("\n"); mp = open(src + ".map").read()
muts = [m for m in lm.generate(lines, frozenset({"count-restated"}), "contracts") if m.desc.startswith("f_fa__0 [p_p__0]: counts 2 restated as 3")]
assert len(muts) == 1, [m.desc for m in muts]
m = muts[0]
head_i = next(i for i, l in enumerate(lines) if l.startswith("method f_fa__0("))
drop = lambda h: re.sub(r" // cerastes:struct-types .*$", "", h)
for name, edit, dr in (("M1_restated", True, False), ("M2_restated_dropped", True, True), ("M0_dropped", False, True)):
    t = list(lines)
    if edit:
        for n, x in m.edits.items(): t[n - 1] = x
    if dr: t[head_i] = drop(t[head_i])
    open(f"build/audit-LW2/y3/{name}.vpr", "w").write("\n".join(t)); open(f"build/audit-LW2/y3/{name}.vpr.map", "w").write(mp)
print(m.desc, sorted(m.edits)); print(lines[head_i][:200])
