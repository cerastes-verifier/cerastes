#!/usr/bin/env python3
"""cons.py <mode> <file> [--fe BIN] [--all]: every constant reachable from the file's own entities, sorted by source
position, with expression presence, holders and source text (the display completed under gdb, see tv.py)."""
import os, shlex, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tv, ildisp

fe = tv.FE
args = [a for a in sys.argv[1:]]
if '--fe' in args:
    i = args.index('--fe'); fe = args[i + 1]; del args[i:i + 2]
mode, path = args[0], os.path.abspath(args[1])
os.makedirs(tv.TMP, exist_ok=True)
with tempfile.TemporaryDirectory(dir=tv.TMP) as tmp:
    out = os.path.join(tmp, 'o.il')
    with open(os.path.join(tmp, 'jobs'), 'w') as jf:
        jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in tv.fe_command(path, mode, ' '.join(args[2:]), fe)[1:]) + '\n')
    env = dict(os.environ, EDG_BASE=os.path.join(tv.PIN, 'edg-base'), JOBS=os.path.join(tmp, 'jobs'))
    r = subprocess.run(['gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), fe], env=env,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if 'added=' not in r.stdout:
        print(r.stdout[-2000:]); sys.exit(1)
    recs = ildisp.parse(open(out, errors='replace'))
unit = ildisp.Unit(recs)
reached, refby, _ = unit.walk()
src = tv.Src(unit)
rows = []
for a in reached:
    c = recs.get(a)
    if c is None or c.kind != 'constant':
        continue
    r = tv.row(unit, recs, c, refby, reached, src, path, mode)
    mark = 'EXPR' if 'has.expr' in c.a else ('REF' if c.a.get('local_expr_ref') == 'TRUE' else 'bare')
    where = r[12]
    line = int(where.split(':')[1]) if where else 0
    col = int(where.split(':')[2]) if where else 0
    rows.append((line, col, '%-5s %-4s %-17s %-13s [%s] pos=%s hold=%s ops=%s val=%s text=%r' % (
        where.split(':', 1)[1] if where else '-', mark, r[3], r[4], r[5], r[6], r[7], r[8], r[11], r[10])))
for row in sorted(rows):
    print(row[2])
