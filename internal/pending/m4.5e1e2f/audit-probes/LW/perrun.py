#!/usr/bin/env python3
"""LW audit: the variants of a unit and each run's problems (j2a's lint, scripts/ on the path)."""
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, sys.argv[1] if len(sys.argv) > 2 else "scripts")
import lint_viper as lv
from pathlib import Path
for f in sys.argv[2:] if len(sys.argv) > 2 else sys.argv[1:]:
    text = Path(f).read_text()
    mp = Path(f + ".map")
    mt = mp.read_text() if mp.exists() else None
    src = lv.split_source(text); decls = lv.declarations(src)
    vs = lv._allocation_variants(src, decls)
    print(f"== {f}: {len(vs)} variants: {[sorted(v) for v in vs]}")
    for v in vs:
        lv._ONLY_ALLOC = v
        r = lv._lint_vpr_once(text, mt, f, str(mp))
        lv._ONLY_ALLOC = None
        print(f"  run {sorted(v)}: {len(r)} problems")
        for x in r[:12]:
            print("    " + x[:300])
