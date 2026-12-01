# usage: python3 -B ensfalse.py <lintdir> <out> <dir-or-file>...   (audit L3)
# For every file whose base is clean under the lint: each `ensures` line of each BODILESS method whose name is a trusted one (alloc_*, zero_arr_*, copy_arr_*, program_start) is replaced, one at a
# time, by `ensures false`; a mutant that lints CLEAN is a trusted clause the lint does not judge.  Reported by (number of allocation tables of the unit >= 2, method kind).
import sys, re, os, importlib.util, collections
from pathlib import Path
from multiprocessing import Pool
lintdir, out = sys.argv[1], sys.argv[2]
def load():
    sys.path.insert(0, str(Path(lintdir) / "scripts"))
    spec = importlib.util.spec_from_file_location("lvx", str(Path(lintdir) / "scripts" / "lint_viper.py"))
    m = importlib.util.module_from_spec(spec); sys.modules["lvx"] = m; spec.loader.exec_module(m); return m
_m = None
def kind(name):
    for p in ("alloc_arr_struct", "zero_arr_struct", "alloc_arr_row", "alloc_arr_mat", "zero_arr_row", "zero_arr_mat", "alloc_arr_", "zero_arr_", "copy_arr_", "alloc_struct_", "alloc_", "program_start"):
        if name.startswith(p): return p
    return None
def run(f):
    global _m
    if _m is None: _m = load()
    text = Path(f).read_text(); mp = Path(f + ".map"); map_text = mp.read_text() if mp.is_file() else None
    try:
        src = _m.split_source(text); decls = _m.declarations(src)
        nv = len(_m._allocation_variants(src, decls)) if hasattr(_m, "_allocation_variants") else 1
    except Exception as e:
        return f, None, 0, []
    if nv < int(os.environ.get("MINVAR", "1")):
        return f, "skip", nv, []
    if _m.lint_vpr(text, map_text, "F", "F.map"):
        return f, "unclean", nv, []
    lines = text.split("\n"); res = []
    for d in decls:
        k = kind(d.name) if d.kind == "method" and not d.has_body else None
        if k is None: continue
        for n in range(d.line + 1, (d.end_line or d.line) + 1):
            if not lines[n - 1].strip().startswith("ensures "): continue
            nl = lines[:]; nl[n - 1] = "  ensures false"
            p = _m.lint_vpr("\n".join(nl), map_text, "F", "F.map")
            res.append((k, d.name, n, len(p)))
    return f, "ok", nv, res
if __name__ == "__main__":
    files = []
    for p in sys.argv[3:]:
        pp = Path(p)
        files += sorted(str(x) for x in pp.rglob("*.vpr") if not x.name.startswith("._")) if pp.is_dir() else [str(pp)]
    with Pool(int(os.environ.get("J", "48"))) as pool:
        res = pool.map(run, files, chunksize=2)
    tab = collections.Counter(); cleanex = collections.defaultdict(list); st = collections.Counter()
    with open(out, "w") as o:
        for f, status, nv, rows in res:
            st[(status, "tables>=2" if nv >= 2 else "one table")] += 1
            for k, name, n, np_ in rows:
                key = ("tables>=2" if nv >= 2 else "one table", k)
                tab[key + ("mutants",)] += 1
                if np_ == 0:
                    tab[key + ("CLEAN",)] += 1; cleanex[key].append(f"{f}:{n}")
                    o.write(f"CLEAN\t{nv}\t{k}\t{name}\t{f}:{n}\n")
    print("files:", dict(st))
    for key in sorted({k[:2] for k in tab}):
        print(f"  {key[0]:10} {key[1]:18} mutants {tab[key + ('mutants',)]:7}  CLEAN {tab[key + ('CLEAN',)]:6}   e.g. {cleanex[key][:2]}")
