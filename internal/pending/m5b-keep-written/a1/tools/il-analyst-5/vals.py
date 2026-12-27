#!/usr/bin/env python3
"""vals.py IL lo hi: every ck_integer constant with lo<=value<=hi: value, origin, expr?, count; and bounds they are."""
import os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp, tv2
recs = ildisp.parse(open(sys.argv[1], errors='replace'))
lo, hi = int(sys.argv[2]), int(sys.argv[3])
bounds = set()
for r in recs.values():
    if r.kind == 'type':
        for p, t in r.refs:
            if p in ('bound_constant',):
                bounds.add(t)
cnt = collections.Counter()
for r in recs.values():
    if r.kind == 'constant' and r.a.get('ck') == 'ck_integer':
        v = tv2.num(r.a.get('integer_value'))
        if v is not None and lo <= v <= hi:
            cnt[(v, (r.a.get('origin') or '-')[-12:], 'e' if 'has.expr' in r.a or r.a.get('local_expr_ref') == 'TRUE' else '',
                 'DEF' if r.a.get('is_named_constant_definition') == 'TRUE' else '', 'bound' if r.addr in bounds else '')] += 1
for k, n in sorted(cnt.items()):
    print(*[x for x in k], 'x%d' % n if n > 1 else '')
