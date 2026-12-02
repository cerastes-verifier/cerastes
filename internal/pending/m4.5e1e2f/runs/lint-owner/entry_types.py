#!/usr/bin/env python3
"""entry_types.py <dir>...: per witness entry, is its type allocated in the file (`method alloc_<type>(`), and does the type appear anywhere in the CODE of the file outside witness comments?"""
import re, sys, collections
from pathlib import Path
tot = collections.Counter()
for d in sys.argv[1:]:
    for f in sorted(Path(d).rglob("*.vpr")):
        if f.name.startswith("._"): continue
        text = f.read_text(errors="replace")
        if "cerastes:struct-types" not in text: continue
        tot["files"] += 1
        code = "\n".join(l.split("//")[0] for l in text.split("\n"))
        allocs = set(re.findall(r"^method alloc_(struct_\d+_\w+)\(", text, re.M))
        bad = False
        for l in text.split("\n"):
            if "cerastes:struct-types" not in l: continue
            for w in l.split("cerastes:struct-types", 1)[1].split():
                m = re.match(r"(.+)=(struct_\d+_\w+)$", w)
                if not m: tot["malformed"] += 1; continue
                t = m.group(2)
                tot["entries"] += 1
                if t in allocs: tot["alloc"] += 1; continue
                bad = True
                tot["no_alloc"] += 1
                tot["no_alloc_type_in_code" if re.search(r"(?<![\w$'])" + re.escape(t) + r"(?![\w$'])", code) or ("_" + t) in code else "no_alloc_type_nowhere"] += 1
        tot["files_with_no_alloc_entry"] += bad
print(dict(tot))
