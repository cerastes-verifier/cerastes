#!/usr/bin/env python3
"""genpos.py IL SOURCE: every `_Generic` of the source has an enk_c11_generic node at its line and column."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp, tv2
recs = ildisp.parse(open(sys.argv[1], errors='replace'))
u = tv2.Ctx(recs).unit
pos = set()
for r in recs.values():
    if r.kind == 'expr-node' and r.a.get('ck') == 'enk_c11_generic':
        seq = r.a.get('position.seq')
        f, line = u.where(int(seq))
        pos.add((line, int(r.a['position.column'])))
src = []
for i, l in enumerate(open(sys.argv[2]).read().split('\n'), 1):
    for m in re.finditer(r'\b_Generic\s*\(', l.split('//')[0]):
        src.append((i, m.start() + 1))
missing = [p for p in src if p not in pos]
print(os.path.basename(sys.argv[2]), 'selections', len(src), 'nodes-at', len(pos & set(src)), 'missing', missing)
