#!/usr/bin/env python3
"""LW2 audit: g1's `program_start` group of `GB_gp__0` restated at 4 cells in three ways (the length fact only; the quantified rows only; both), printed, and judged by the base and lint42; and the
restated text written to build/audit-LW2/g/g1_gp_at_4.vpr.  usage (lane audit container): python3 build/audit-LW2/g/restate2.py"""
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lintcmp
new = lintcmp.load_lint("scripts", "new"); base = lintcmp.load_lint("build/audit-LW/base", "base")
path = "build/audit-LW2/g/out/g1_one_type_global.c23.vpr"
src = open(path).read().split("\n"); mp = open(path + ".map").read()
g = "GB_gp__0"
for what in ("fact", "rows", "both"):
    lines = list(src)
    start = next(i for i, l in enumerate(lines) if l.startswith("method program_start"))
    end = next(i for i in range(start + 1, len(lines)) if lines[i].strip() == "decreases _")
    for i in range(start + 1, end):
        x = lines[i]
        if what in ("fact", "both"):
            x = x.replace(f"(len(member(loc({g}(), 0), 1)) == 3)", f"(len(member(loc({g}(), 0), 1)) == 4)")
        if what in ("rows", "both") and f"member(loc({g}(), 0), 1), k)" in x:
            x = x.replace("(k < 3)", "(k < 4)")
        if x != lines[i]:
            print(f"  {what} line {i + 1}: {x.strip()[:190]}")
        lines[i] = x
    t = "\n".join(lines)
    if what == "both":
        open("build/audit-LW2/g/g1_gp_at_4.vpr", "w").write(t); open("build/audit-LW2/g/g1_gp_at_4.vpr.map", "w").write(mp)
    b = lintcmp.lint_text(base, t, mp, "F"); nn = lintcmp.lint_text(new, t, mp, "F")
    print(f"{what}: base: {'refused ' + b[0][:150] if b else 'CLEAN'}; lint42: {'refused ' + nn[0][:150] if nn else 'CLEAN'}")
