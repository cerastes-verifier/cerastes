#!/usr/bin/env python3
"""LW2 audit: lint-owner report 5's discarded twin (x4's `gp` rows restated at Q's count, entry intact), from lint_mutate's count-restated generator over the part_w fixture e1e2f_lw_x4_global_zero,
trusted and contracts scopes; each mutant of `GB_gp__0` judged by the base and by lint42.  usage (lane audit container, /work/cerastes): python3 build/audit-LW2/x4twin.py"""
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_mutate as lm, lintcmp
new = lintcmp.load_lint("scripts", "new"); base = lintcmp.load_lint("build/audit-LW/base", "base")
rel = "scripts/testdata/part_w/e1e2f_lw_x4_global_zero.vpr"
lines = open(rel).read().split("\n"); mp = open(rel + ".map").read()
seen = set()
for scope in ("trusted", "contracts"):
    for m in lm.generate(lines, frozenset({"count-restated"}), scope):
        if m.desc in seen:
            continue
        seen.add(m.desc)
        t = "\n".join(lines[i - 1] if i not in m.edits else m.edits[i] for i in range(1, len(lines) + 1))
        n = lintcmp.lint_text(new, t, mp, "F"); b = lintcmp.lint_text(base, t, mp, "F")
        print(f"{scope}: {m.desc} | base: {'refused' if b else 'CLEAN'} | lint42: {'refused' if n else 'CLEAN'} | {(n or b or [''])[0][:160]}")
