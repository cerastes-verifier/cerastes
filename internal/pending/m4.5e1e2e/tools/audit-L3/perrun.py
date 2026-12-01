# usage: python3 -B perrun.py <lintdir> <vpr>: the problems of each per-table run (`_ONLY_ALLOC` variant) of lint_vpr and of the combined run (audit L3 diagnosis)
import sys, importlib.util
from pathlib import Path
lintdir, f = sys.argv[1], sys.argv[2]
sys.path.insert(0, str(Path(lintdir) / "scripts"))
spec = importlib.util.spec_from_file_location("lv", str(Path(lintdir) / "scripts" / "lint_viper.py"))
lv = importlib.util.module_from_spec(spec); sys.modules["lv"] = lv; spec.loader.exec_module(lv)
text = Path(f).read_text(); mp = Path(f + ".map"); map_text = mp.read_text() if mp.is_file() else None
src = lv.split_source(text); decls = lv.declarations(src)
variants = lv._allocation_variants(src, decls)
print("variants:", [sorted(v) for v in variants])
for v in variants:
    lv._ONLY_ALLOC = v
    try:
        r = lv._lint_vpr_once(text, map_text, "F", "F.map")
    finally:
        lv._ONLY_ALLOC = None
    print(f"-- run {sorted(v)}: {len(r)} problems")
    for x in r: print("   ", x[:170])
r = lv.lint_vpr(text, map_text, "F", "F.map")
print(f"-- combined: {len(r)}")
for x in r: print("   ", x[:170])
