#!/usr/bin/env python3
"""count_loaded_variants.py <scripts dir> <bat2.tsv> <dir>...   (lane; read only)
(1) the loaded-restated mutants (scope contracts, ALL of them, uncapped) of the files whose unit has TWO OR MORE allocation variants (a colliding table key): their number, and how many of the files;
(2) the breakdown of the CLEAN loaded-restated mutants of bat2.tsv by (old count -> new count) and by hv_/v_ptr."""
import collections, re, sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
import lint_viper as lv, lint_mutate as lm
tot = collections.Counter()
for root in sys.argv[3:]:
    for f in sorted(Path(root).rglob("*.vpr")):
        text = f.read_text(errors="replace"); lines = text.split("\n")
        src = lv.split_source(text); decls = lv.declarations(src)
        if len(lv._allocation_variants(src, decls)) < 2:
            continue
        tot["files_with_2+_variants"] += 1
        muts = [m for m in lm.generate(lines, frozenset({"loaded-restated"}), "contracts") if m.cls == "loaded-restated"]
        tot["loaded_restated_mutants_in_them"] += len(muts)
        tot["files_with_such_a_mutant"] += bool(muts)
print(dict(tot))
br = collections.Counter()
for row in Path(sys.argv[2]).read_text().splitlines():
    f = row.split("\t")
    if f[0] != "CLEAN" or f[1] != "loaded-restated":
        continue
    m = re.search(r"counts (\d+) restated as (\d+)", f[4])
    text = Path(f[2]).read_text().split("\n")[int(f[3]) - 1]
    code = lm.strip_acc(text.split("//", 1)[0])
    kind = "hv_" if re.search(r"(?<![\w$'.])hv_", code) else "v_ptr"
    br[(kind, f"{m.group(1)}->{m.group(2)}")] += 1
for k, v in sorted(br.items(), key=lambda kv: -kv[1]): print(v, k)
