#!/usr/bin/env python3
"""count_430.py <scripts dir> <out> <dir>...   (lane lint; reads only)
Question 430: COUNT the row groups rooted at a `function` formal (pf_*, hva_* and any other bodied non-prelude `function` with a `Ref` formal) that READ a structure type's table (the same
ablation the lint uses: the allocations' sources blanked, and their counts +1000; a group clean as written and refused under either reads a table).  Prints per file with a count and the totals.
Also the shape count: the number of such functions with a Ref formal, and with a line that has a `member(` chain from the formal."""
import re, sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
import lint_viper as lv
PRELUDE = {"loc", "member", "lvloc", "block_of", "offset_of", "parent_of", "len"}
tot = {"files": 0, "units_with_alloc": 0, "functions_with_ref_formal": 0, "functions_with_member_chain": 0, "groups_read_table": 0, "groups_total": 0}
rows = []
for root in sys.argv[3:]:
    for f in sorted(Path(root).rglob("*.vpr")):
        text = f.read_text(errors="replace")
        mp = Path(str(f) + ".map")
        mt = mp.read_text() if mp.exists() else None
        tot["files"] += 1
        src = lv.split_source(text)
        decls = lv.declarations(src)
        if not lv.struct_alloc_types(decls):
            continue
        tot["units_with_alloc"] += 1
        cand = {}
        for d in decls:
            if d.kind != "function" or d.name in PRELUDE or d.name.startswith("GB_"):
                continue
            head = src.code[d.line - 1]
            refs = {m.group(1) for m in re.finditer(r"([\w$']+): Ref", head)}
            if not refs:
                continue
            tot["functions_with_ref_formal"] += 1
            body = [n for n in range(d.line, (d.end_line or d.line) + 1)]
            groups = {}
            for n in body:
                r = lv._receiver_of_line(src.code[n - 1])
                if r in refs and not lv.loads_a_pointer(src.code[n - 1]):
                    groups.setdefault((d.name, r), []).append(n)
            if any("member(" in src.code[n - 1] for n in body):
                tot["functions_with_member_chain"] += 1
            cand.update(groups)
        if not cand:
            continue
        tot["groups_total"] += len(cand)
        base = lv._lint_vpr_once(text, mt, "x", "x.map") if False else None
        prefix = re.compile(r"x:([0-9]+): ")
        asw = {int(m.group(1)) for x in lv.lint_vpr(text, mt, "x", "x.map") if (m := prefix.match(x))}
        hit = set()
        for abl in lv._ablated_texts(text, decls):
            for x in lv._lint_vpr_once(abl, mt, "x", "x.map"):
                m = prefix.match(x)
                if m:
                    ln = int(m.group(1))
                    for g, ls in cand.items():
                        if ln in ls and not any(n in asw for n in ls):
                            hit.add(g)
        if hit:
            tot["groups_read_table"] += len(hit)
            rows.append(f"{f}\t{sorted(hit)}")
Path(sys.argv[2]).write_text("\n".join(rows) + "\n")
print(tot)
