#!/usr/bin/env python3
"""LW2 audit: lint-owner report 5's discarded twin by hand: in the part_w fixture e1e2f_lw_x4_global_zero, `program_start`'s rows of `GB_gp__0` (struct P, member 1 of 3 cells) restated at Q's 2
(the length fact in the first row and the four quantified rows' `(k < 3)`), the entry `GB_gp__0=struct_1_P` intact; judged by the base and by lint42.  usage (lane audit container): python3 build/audit-LW2/x4hand.py"""
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lintcmp
new = lintcmp.load_lint("scripts", "new"); base = lintcmp.load_lint("build/audit-LW/base", "base")
rel = "scripts/testdata/part_w/e1e2f_lw_x4_global_zero.vpr"
lines = open(rel).read().split("\n"); mp = open(rel + ".map").read()
N = int(sys.argv[1]) if len(sys.argv) > 1 else 2
start = next(i for i, l in enumerate(lines) if l.startswith("method program_start"))
end = next(i for i in range(start + 1, len(lines)) if lines[i].strip() == "decreases _")
n = 0
for i in range(start + 1, end):
    if "GB_gp__0" in lines[i]:
        new_l = lines[i].replace("(len(member(loc(GB_gp__0(), 0), 1)) == 3)", f"(len(member(loc(GB_gp__0(), 0), 1)) == {N})")
        if "member(loc(GB_gp__0(), 0), 1), k)" in new_l:
            new_l = new_l.replace("(k < 3)", f"(k < {N})")
        n += new_l != lines[i]
        lines[i] = new_l
t = "\n".join(lines)
open(f"build/audit-LW2/x4_gp_at_{N}.vpr", "w").write(t); open(f"build/audit-LW2/x4_gp_at_{N}.vpr.map", "w").write(mp)
b = lintcmp.lint_text(base, t, mp, "F"); nn = lintcmp.lint_text(new, t, mp, "F")
print(f"rows edited {n}; base: {'refused ' + b[0][:200] if b else 'CLEAN'}; lint42: {'refused ' + nn[0][:200] if nn else 'CLEAN'}")
