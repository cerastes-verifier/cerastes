#!/usr/bin/env python3
"""LW2 audit: every problem of every allocation variant's run (uncapped), with the group (`_receiver_of_line`) of its line.  usage: python3 build/audit-LW2/perrun2.py <lint scripts dir> <file.vpr>..."""
import sys, re
sys.dont_write_bytecode = True
sys.path.insert(0, sys.argv[1])
import lint_viper as lv
for f in sys.argv[2:]:
    text = open(f).read()
    try:
        mt = open(f + ".map").read()
    except OSError:
        mt = None
    src = lv.split_source(text); decls = lv.declarations(src)
    vs = lv._allocation_variants(src, decls)
    print(f"== {f}: {len(vs)} variants: {[sorted(v) for v in vs]}")
    for v in vs:
        lv._ONLY_ALLOC = v
        r = lv._lint_vpr_once(text, mt, f, f + ".map")
        lv._ONLY_ALLOC = None
        print(f"  run {sorted(v)}: {len(r)} problems")
        for x in r:
            m = re.match(re.escape(f) + r":([0-9]+): ", x)
            ln = int(m.group(1)) if m else 0
            dname = next((d.name for d in decls if d.line <= ln <= (d.end_line or d.line)), "")
            print(f"    {ln} [{dname} / {lv._receiver_of_line(src.code[ln - 1]) if ln else ''}] {x[len(m.group(0)) if m else 0:][:110]}")
