import sys, re
from pathlib import Path
sys.path.insert(0, sys.argv[1])
import lint_viper as lv
tot = {"files": 0, "files_with_pf_method": 0, "pf_method_groups": 0, "pf_groups_read_table": 0, "pf_groups_with_a_struct_alloc_unit": 0}
for root in sys.argv[2:]:
    for f in sorted(Path(root).rglob("*.vpr")):
        text = f.read_text(errors="replace")
        mp = Path(str(f) + ".map")
        mt = mp.read_text() if mp.exists() else None
        tot["files"] += 1
        src = lv.split_source(text); decls = lv.declarations(src)
        if not any(d.kind == "method" and d.name.startswith("pf_") for d in decls):
            continue
        tot["files_with_pf_method"] += 1
        groups = {g: l for g, l in lv.witness_groups(src, decls).items() if g[0].startswith("pf_")}
        tot["pf_method_groups"] += len(groups)
        if not lv.struct_alloc_types(decls) or not groups:
            continue
        tot["pf_groups_with_a_struct_alloc_unit"] += len(groups)
        prefix = re.compile(r"x:([0-9]+): ")
        asw = {int(m.group(1)) for x in lv.lint_vpr(text, mt, "x", "x.map") if (m := prefix.match(x))}
        hit = set()
        for abl in lv._ablated_texts(text, decls):
            for x in lv._lint_vpr_once(abl, mt, "x", "x.map"):
                m = prefix.match(x)
                if m:
                    ln = int(m.group(1))
                    for g, ls in groups.items():
                        if ln in ls and not any(n in asw for n in ls):
                            hit.add(g)
        tot["pf_groups_read_table"] += len(hit)
print(tot)
