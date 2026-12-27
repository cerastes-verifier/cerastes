#!/usr/bin/env python3
"""lintrun.py NAME=VPR:MAP...   the base lint's problems (lint_viper.lint_vpr of base-wt) on each file."""
import sys
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/base-wt/scripts')
import lint_viper as lv
for spec in sys.argv[1:]:
    name, rest = spec.split('=', 1)
    vpr, mp = rest.split(':')
    res = lv.lint_vpr(open(vpr).read(), open(mp).read(), vpr)
    probs = res if isinstance(res, list) else getattr(res, 'problems', res)
    if isinstance(res, tuple):
        probs = res[0]
    print(name, len(probs))
    for p in probs:
        t = str(p).split(".vpr:", 1)[-1]
        print("    ", t[:int(__import__("os").environ.get("W", "170"))])
