import sys, re
sys.path.insert(0, sys.argv[1] + '/tools')
import ildisp
recs = ildisp.parse(open(sys.argv[2], errors='replace').read().split('\n'))
u = ildisp.Unit(recs)
for r in recs.values():
    if r.kind != 'constant':
        continue
    s = r.a.get('source_corresp.decl_position.seq')
    if not s or not int(s) or not u.is_own_seq(int(s)):
        continue
    f, line = u.where(int(s))
    if line in (66, 186):
        print(line, r.a.get('source_corresp.decl_position.column'), r.a.get('kind'), r.a.get('integer_value'),
              'expr' if 'expr' in r.a or any(p == 'expr' for p, t in r.refs) else '-', 'origin=%s' % r.a.get('origin'), 'def=%s' % r.a.get('is_named_constant_definition'), 'orig_type' if 'orig_type' in r.a or any(p=='orig_type' for p,t in r.refs) else '')
