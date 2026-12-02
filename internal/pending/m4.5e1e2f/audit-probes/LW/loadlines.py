#!/usr/bin/env python3
"""LW item 5/1 follow-up: the files whose witnessed methods hold a line that states len(member(p_..., k)) == N (N>1) AND loads a pointer (or names hv_); print those not covered by te_*.tsv."""
import os, re, sys
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_viper as lv
covered = set()
for t in sys.argv[1:]:
    for l in open(t):
        covered.add(os.path.realpath(l.split("\t")[0]))
files = set()
for root in ("build/audit-LW/regen", "build/audit-LW/vir"):
    for d, _ds, fs in os.walk(root):
        for f in fs:
            if not f.endswith(".vpr"): continue
            p = os.path.join(d, f); lines = open(p).read().split("\n"); w = False
            for l in lines:
                if l.startswith("method "): w = "cerastes:struct-types" in l; continue
                if w and re.search(r"len\(member\(p_[\w$']+, \d+\)\) == ([2-9]|\d\d)", l) and (lv.loaded_types(l) or re.search(r"(?<![\w$'.])hv_", l)):
                    files.add(p); break
print(len(files), "files;", len([f for f in files if os.path.realpath(f) in covered]), "covered by the two-edit runs", file=sys.stderr)
for f in sorted(files):
    if os.path.realpath(f) not in covered: print(f)
