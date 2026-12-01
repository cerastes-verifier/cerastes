# run on the box: makes regroup2.py = regroup.py that (ONETABLE=1) skips units with two or more allocation tables and keys program_start by the row's binder count
p = "build/audit-L3/tools/regroup.py"; t = open(p).read()
t = t.replace('    if _m.lint_vpr(text, map_text, "F", "F.map"): return f, "unclean", []',
              '    if os.environ.get("ONETABLE") and len(_m._allocation_variants(src, decls)) >= 2: return f, "two-table (skipped)", []\n    if _m.lint_vpr(text, map_text, "F", "F.map"): return f, "unclean", []')
t = t.replace('                res.append((k, tag, d.name, n, len(p)))',
              '                nb = mm.group(2).split("::")[0].count(": Int") if mm.group(2).startswith("forall") else 0\n                res.append((k if k != "program_start" else f"program_start/{nb}b", tag, d.name, n, len(p)))')
assert "ONETABLE" in t and "program_start/" in t
open("build/audit-L3/tools/regroup2.py", "w").write(t)
