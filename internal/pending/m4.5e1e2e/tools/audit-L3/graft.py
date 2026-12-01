# usage: python3 -B graft.py <vpr> <spec.py> <lintdir>...   (audit L3): grafts with INSERTED lines; the position map is shifted with the text, an inserted `assert` takes a copy of a named line's map entry
# spec.py defines GRAFTS = [(name, [op, ...])], op = ("rep", line, old|None, new) | ("ins", after_line, text, copy_map_of_line|None); lines are those of the ORIGINAL file
import sys, importlib.util, runpy
from pathlib import Path
f, spec, lintdirs = sys.argv[1], sys.argv[2], sys.argv[3:]
sys.argv = [spec, f]
GR = runpy.run_path(spec)["GRAFTS"]
text = Path(f).read_text(); mp = Path(f + ".map"); map_text = mp.read_text()
lines = text.split("\n")
mods = []
for i, ld in enumerate(lintdirs):
    sys.path.insert(0, str(Path(ld) / "scripts"))
    s = importlib.util.spec_from_file_location(f"lv{i}", str(Path(ld) / "scripts" / "lint_viper.py"))
    m = importlib.util.module_from_spec(s); sys.modules[f"lv{i}"] = m; s.loader.exec_module(m); sys.path.pop(0)
    mods.append((Path(ld).name, m))
def apply(ops):
    reps = {}; ins = {}
    for op in ops:
        if op[0] == "rep":
            _, ln, old, new = op
            cur = reps.get(ln, lines[ln - 1])
            if old is not None and old not in cur: raise ValueError(f"`{old}` not on line {ln}: {cur[:120]}")
            reps[ln] = new if old is None else cur.replace(old, new)
        else:
            _, after, txt, cm = op
            ins.setdefault(after, []).append((txt, cm))
    out = []; newno = {}; extra = []
    for ln in range(1, len(lines) + 1):
        out.append(reps.get(ln, lines[ln - 1])); newno[ln] = len(out)
        for txt, cm in ins.get(ln, []):
            out.append(txt)
            if cm is not None: extra.append((len(out), cm))
    ml = []
    bymap = {}
    for row in map_text.split("\n"):
        parts = row.split("\t")
        if parts and parts[0].isdigit():
            bymap.setdefault(int(parts[0]), []).append(parts)
            parts = [str(newno[int(parts[0])])] + parts[1:]
            ml.append((int(parts[0]), "\t".join(parts)))
        else:
            ml.append((None, row))
    for newln, cm in extra:
        for parts in bymap.get(cm, []):
            ml.append((newln, "\t".join([str(newln)] + parts[1:])))
    head = [r for n, r in ml if n is None and r.strip()]
    body = sorted((x for x in ml if x[0] is not None), key=lambda x: x[0])
    return "\n".join(out), "\n".join(head + [r for _n, r in body]) + "\n", newno
print("base:", "  ".join(f"{n}={len(m.lint_vpr(text, map_text, 'F', 'F.map'))}" for n, m in mods))
t0, m0, _ = apply([])
print("identity graft:", "  ".join(f"{n}={len(m.lint_vpr(t0, m0, 'F', 'F.map'))}" for n, m in mods))
for name, ops in GR:
    try:
        t, mt, newno = apply(ops)
    except ValueError as e:
        print(f"  !! {name}: {e}"); continue
    res = []
    for n, m in mods:
        p = m.lint_vpr(t, mt, "F", "F.map")
        at = sorted({int(x.split(":")[1]) for x in p})
        res.append(f"{n}={'CLEAN' if not p else 'refused@' + ','.join(map(str, at[:5]))}" + (f" [{p[0].split(': ', 1)[1][:60]}]" if p and len(mods) <= 2 else ""))
    print(f"  {name:58} " + "  ".join(res))
