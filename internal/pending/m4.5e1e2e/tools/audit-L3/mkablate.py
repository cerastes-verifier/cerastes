# usage: python3 -B mkablate.py <src lint dir> <dst lint dir> <ablation>...   (audit L3: scratch copies of the snapshot's lint with ONE admission removed; each replacement must occur exactly once)
import sys, os, shutil
from pathlib import Path
src, dst, abl = sys.argv[1], sys.argv[2], sys.argv[3:]
R = {
 # (E) the three-binder branch of aggregate_array_problem
 "quant3": ("        if m is None and (m3 := AGG_QUANT3_RE.match(text)) is not None:\n",
            "        if m is None and False and (m3 := AGG_QUANT3_RE.match(text)) is not None:\n"),
 # (E) the nested length facts
 "nested": ("                if \"forall\" in cons:\n                    lens_parts, nested_lens, why = agg_lens_nested_parts(raw)\n",
            "                if False:\n                    lens_parts, nested_lens, why = agg_lens_nested_parts(raw)\n"),
 # (E) the leaf key alone
 "leafkey": ("            leaves[((chain[0], arr_count), (0, mat_count))] = t\n",
             "            pass  # ABLATED: the matrix leaf is not recorded\n"),
 # (C) admission 1: decay roots
 "decay": ("        if x not in roots and sm is not None and sm.group(\"y\") == sm.group(\"o\") and (sm.group(\"y\") in roots or sm.group(\"y\") in decay_roots):\n",
           "        if x not in roots and sm is not None and sm.group(\"y\") == sm.group(\"o\") and sm.group(\"y\") in roots:\n"),
 # (C) admission 1 narrowed to what its text says: only a global whose group is an array of STRUCTURES (not a matrix) -- see mk in the report; placeholder, built by hand if needed
 # (C) admission 2: the sarr-lens filter
 "sarrlens": ("_is_sarr_lens(pq) and f\"{pk[0]}()\" in row), None)\n", "_is_sarr_lens(pq)), None)\n"),
}
os.makedirs(Path(dst) / "scripts", exist_ok=True)
t = (Path(src) / "scripts" / "lint_viper.py").read_text()
for a in abl:
    old, new = R[a]
    assert t.count(old) == 1, (a, t.count(old))
    t = t.replace(old, new)
(Path(dst) / "scripts" / "lint_viper.py").write_text(t)
shutil.copy(Path(src) / "scripts" / "run_tests.py", Path(dst) / "scripts" / "run_tests.py")
if not (Path(dst) / "internal").exists():
    os.symlink("/work/cerastes/internal", Path(dst) / "internal")
print(dst, abl, "ok")
