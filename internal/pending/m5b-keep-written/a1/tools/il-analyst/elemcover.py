#!/usr/bin/env python3
"""elemcover.py <mode> <file>...: for every bare (no expr, no ref) positionless element of a container, whether some
enclosing container meets C1 (a) as a whole (has an expression or reference)."""
import os, shlex, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tv, ildisp

def one(mode, path):
    with tempfile.TemporaryDirectory(dir=tv.TMP) as tmp:
        out = os.path.join(tmp, 'o.il')
        with open(os.path.join(tmp, 'jobs'), 'w') as jf:
            jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in tv.fe_command(path, mode, '', tv.FE)[1:]) + '\n')
        env = dict(os.environ, EDG_BASE=os.path.join(tv.PIN, 'edg-base'), JOBS=os.path.join(tmp, 'jobs'))
        subprocess.run(['gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), tv.FE], env=env,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        recs = ildisp.parse(open(out, errors='replace'))
    unit = ildisp.Unit(recs)
    reached, refby, _ = unit.walk()
    parent = {}
    for r in recs.values():
        if r.kind == 'constant' and r.a.get('ck') == 'ck_aggregate':
            first = [t for p, t in r.refs if p == 'first_constant']
            t = first[0] if first else None
            while t and t in recs:
                parent[t] = r.addr
                nx = [u for p, u in recs[t].refs if p == 'next']
                t = nx[0] if nx else None
        if r.kind == 'constant' and r.a.get('ck') == 'ck_init_repeat':
            for p, t in r.refs:
                if p == 'constant':
                    parent[t] = r.addr
    res = []
    for a in reached:
        c = recs.get(a)
        if c is None or c.kind != 'constant' or a not in parent or 'has.expr' in c.a or c.a.get('local_expr_ref'):
            continue
        if ildisp.pos_of(c) is not None:
            continue
        x, covered = a, False
        while x in parent:
            x = parent[x]
            if 'has.expr' in recs[x].a or recs[x].a.get('local_expr_ref'):
                covered = True
                break
        res.append((c.a.get('ck'), c.a.get('integer_value', ''), 'COVERED' if covered else 'NOT-COVERED',
                    'zero' if c.a.get('integer_value', '').rstrip('UL') == '0' else 'nonzero'))
    return res

for f in sys.argv[2:]:
    r = one(sys.argv[1], os.path.abspath(f))
    import collections
    print(os.path.basename(f), dict(collections.Counter((a[0], a[2], a[3]) for a in r)))
