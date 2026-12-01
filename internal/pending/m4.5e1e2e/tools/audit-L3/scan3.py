# usage: python3 -B scan3.py <lintdir> <dir>...   (audit L3, checklist 3): what `lint_duplicate_quantified_clauses` does not read: quantified requires/ensures rows with `len(` of the methods it reads, by what else they hold
import sys, re, collections, importlib.util
from pathlib import Path
lintdir = sys.argv[1]
sys.path.insert(0, str(Path(lintdir) / "scripts"))
spec = importlib.util.spec_from_file_location("lvx", str(Path(lintdir) / "scripts" / "lint_viper.py"))
lv = importlib.util.module_from_spec(spec); sys.modules["lvx"] = lv; spec.loader.exec_module(lv)
c = collections.Counter(); ex = {}; dup = collections.Counter(); nfiles = 0
for d in sys.argv[2:]:
    for f in sorted(Path(d).rglob("*.vpr")):
        if f.name.startswith("._"): continue
        try:
            src = lv.split_source(f.read_text()); decls = lv.declarations(src)
        except Exception: continue
        nfiles += 1
        for dd in decls:
            if dd.kind != "method" or lv._count_source_decl(dd) or dd.name.startswith((lv.ARR_COPY_PREFIX, lv.ROW_ALLOC_PREFIX, lv.ROW_ZERO_PREFIX)): continue
            seen = collections.Counter()
            for kw, n, text in lv.clause_texts(src, dd):
                if kw not in ("requires", "ensures") or not text.lstrip().startswith("forall"): continue
                if "len(" not in text: continue
                kind = ("acc + len" if "acc(" in text else "flag/value + len" if re.search(r"\.[vd]_", text) else "length facts only")
                c[kind] += 1; ex.setdefault(kind, f"{f}:{n}")
                seen[(kw, lv.norm_viper(text))] += 1
            for k, v in seen.items():
                if v > 1: dup[("doubled row with len(", v)] += 1
print(f"{nfiles} files")
for k, n in c.items(): print(f"  skipped rows: {n:7}  {k:22} e.g. {ex[k]}")
for k, n in dup.items(): print(f"  {k}: {n} (method, row) pairs in real text")
