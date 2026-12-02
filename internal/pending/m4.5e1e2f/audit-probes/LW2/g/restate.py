#!/usr/bin/env python3
"""LW2 audit: a `program_start` group of a structure global `GB_gp__0` whose member 1 is an array of 3, restated CONSISTENTLY at N cells (the length fact and every quantified row's `(k < 3)`), entry intact;
judged by the base and by lint42.  usage (lane audit container): python3 build/audit-LW2/g/restate.py <file.vpr> <N>..."""
import sys, re
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lintcmp
new = lintcmp.load_lint("scripts", "new"); base = lintcmp.load_lint("build/audit-LW/base", "base")
path = sys.argv[1]
src_lines = open(path).read().split("\n"); mp = open(path + ".map").read()
g = re.search(r"GB_gp__[0-9]+", "\n".join(src_lines)).group(0)
for N in sys.argv[2:]:
    lines = list(src_lines)
    start = next(i for i, l in enumerate(lines) if l.startswith("method program_start"))
    end = next(i for i in range(start + 1, len(lines)) if lines[i].strip() == "decreases _")
    n = 0
    for i in range(start + 1, end):
        if g in lines[i]:
            x = lines[i].replace(f"(len(member(loc({g}(), 0), 1)) == 3)", f"(len(member(loc({g}(), 0), 1)) == {N})")
            if f"member(loc({g}(), 0), 1), k)" in x:
                x = x.replace("(k < 3)", f"(k < {N})")
            n += x != lines[i]
            lines[i] = x
    t = "\n".join(lines)
    b = lintcmp.lint_text(base, t, mp, "F"); nn = lintcmp.lint_text(new, t, mp, "F")
    print(f"{path} N={N}: rows edited {n}; base: {'refused ' + b[0][:160] if b else 'CLEAN'}; lint42: {'refused ' + nn[0][:160] if nn else 'CLEAN'}")
