# usage: python3 -B mutlines.py <vpr> <spec.py> <lintdir>...: in-memory line mutants of a real file under several lints (audit L3)
# spec.py defines MUTS = [(name, line_number, old_substring, new_substring) | (name, line_number, None, whole_new_line) | (name, [(line, old, new), ...])]
import sys, importlib.util, runpy
from pathlib import Path
f, spec, lintdirs = sys.argv[1], sys.argv[2], sys.argv[3:]
MUTS = runpy.run_path(spec)["MUTS"]
text = Path(f).read_text(); mp = Path(f + ".map"); map_text = mp.read_text() if mp.is_file() else None
lines = text.split("\n")
mods = []
for i, ld in enumerate(lintdirs):
    sys.path.insert(0, str(Path(ld) / "scripts"))
    spec_ = importlib.util.spec_from_file_location(f"lv{i}", str(Path(ld) / "scripts" / "lint_viper.py"))
    m = importlib.util.module_from_spec(spec_); sys.modules[f"lv{i}"] = m; spec_.loader.exec_module(m)
    sys.path.pop(0)
    mods.append((Path(ld).name, m))
print("base:", "  ".join(f"{n}={len(m.lint_vpr(text, map_text, 'F', 'F.map'))}" for n, m in mods))
for mu in MUTS:
    name = mu[0]
    edits = mu[1] if isinstance(mu[1], list) else [mu[1:]]
    nl = lines[:]
    ok = True
    for ln, old, new in edits:
        if old is None:
            nl[ln - 1] = new
        else:
            if old not in nl[ln - 1]:
                ok = False; print(f"  !! {name}: `{old}` not on line {ln}"); break
            nl[ln - 1] = nl[ln - 1].replace(old, new)
    if not ok: continue
    res = []
    for n, m in mods:
        p = m.lint_vpr("\n".join(nl), map_text, "F", "F.map")
        at = sorted({int(x.split(":")[1]) for x in p})
        res.append(f"{n}={'CLEAN' if not p else 'refused@' + ','.join(map(str, at[:6]))}")
    print(f"  {name:44} " + "  ".join(res))
