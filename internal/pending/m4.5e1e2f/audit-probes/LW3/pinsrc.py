#!/usr/bin/env python3
"""LW3 audit, item 6 (the exception to 'a dropped entry is a refusal'): which methods the question-380 reader pins counts from (`_ALLOC_LIKE_PREFIXES`) state `len(member(...)) == N` (N != 1) and are NOT
perturbed by `_ablated_texts` (`_is_type_table_source`)?  Counted by method-name family over corpora.  usage: python3 build/audit-LW3/pinsrc.py <dir>..."""
import sys, re, collections
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_viper as lv, lintcmp
fam = collections.Counter(); files = collections.Counter(); ex = {}
for c in sys.argv[1:]:
    for f in lintcmp.corpus_files(c):
        text = open(f, errors="replace").read()
        src = lv.split_source(text); decls = lv.declarations(src)
        for d in decls:
            if d.kind != "method" or not d.name.startswith(lv._ALLOC_LIKE_PREFIXES) or lv._is_type_table_source(d.name):
                continue
            facts = set()
            for ln in range(d.line, (d.end_line or d.line) + 1):
                facts |= {x for x in lv._len_member_facts(lv.norm_viper(src.code[ln - 1]), True) if x[1] != 1}
            if facts:
                k = re.sub(r"[0-9]+", "N", d.name)
                fam[k] += 1; files[k] += 1; ex.setdefault(k, (f, d.name, sorted(facts)[:3]))
for k, n in fam.most_common():
    print(f"{n:6d} {k:40s} e.g. {ex[k][0].split('/')[-1]} {ex[k][1]} {ex[k][2]}")
print("families", len(fam))
