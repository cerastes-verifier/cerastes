#!/usr/bin/env python3
"""strs.py IL: every ck_string whose value is not library noise: value, origin, position, holders."""
import os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp, tv2
recs = ildisp.parse(open(sys.argv[1], errors='replace'))
cx = tv2.Ctx(recs)
refby = collections.defaultdict(list)
for r in recs.values():
    for p, t in r.refs:
        if p != 'next':
            refby[t].append(r)
want = sys.argv[2:]
for r in recs.values():
    if r.kind == 'constant' and r.a.get('ck') == 'ck_string':
        v = r.a.get('value', '')
        if want and not any(w == v for w in want):
            continue
        h = sorted({x.kind for x in refby.get(r.addr, [])})
        print(v[:30], r.a.get('origin', '-'), cx.where_str(r), 'refs', len(refby.get(r.addr, [])), h,
              'e' if 'has.expr' in r.a else '', 'lref' if r.a.get('local_expr_ref') == 'TRUE' else '')
