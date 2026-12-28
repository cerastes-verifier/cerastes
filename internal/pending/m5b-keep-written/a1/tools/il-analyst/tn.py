#!/usr/bin/env python3
"""tn.py <mode> <file>: every array type of the completed display with its count and bound_constant, and the other
numbers from written constant expressions (designators, repeats, bit fields, alignments, noexcept, vector sizes)."""
import os, shlex, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tv, ildisp

mode, path = sys.argv[1], os.path.abspath(sys.argv[2])
os.makedirs(tv.TMP, exist_ok=True)
with tempfile.TemporaryDirectory(dir=tv.TMP) as tmp:
    out = os.path.join(tmp, 'o.il')
    with open(os.path.join(tmp, 'jobs'), 'w') as jf:
        jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in tv.fe_command(path, mode, '', tv.FE)[1:]) + '\n')
    env = dict(os.environ, EDG_BASE=os.path.join(tv.PIN, 'edg-base'), JOBS=os.path.join(tmp, 'jobs'))
    r = subprocess.run(['gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), tv.FE], env=env,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if 'added=' not in r.stdout:
        print(r.stdout[-3000:]); sys.exit(1)
    text = open(out, errors='replace').read()
recs = ildisp.parse(text.split('\n'))
unit = ildisp.Unit(recs)
src = tv.Src(unit)


def show(a):
    c = recs.get(a)
    if c is None:
        return '?'
    v = c.a.get('integer_value', c.a.get('value', ''))
    bits = 'expr' if 'has.expr' in c.a else ('ref' if c.a.get('local_expr_ref') == 'TRUE' else 'bare')
    return '%s(%s %s)' % (v, c.a.get('ck', '?'), bits)


keys = ('number_of_elements', 'bound_constant', 'bit_size', 'bit_size_constant', 'alignment', 'noexcept_arg',
        'is_noexcept', 'explicit', 'vector_size', 'size_constant', 'array_element', 'count', 'int_kind',
        'designator', 'range_end', 'case_value', 'declared_bit_size', 'width', 'is_bit_field', 'repeat')
for rec in recs.values():
    own = unit.own(rec)
    hits = []
    for k, v in rec.a.items():
        k2 = k.rsplit('.', 1)[-1]
        if any(x == k2 for x in keys) or k2 == 'int_kind' and '_BitInt' in v:
            if k2 in ('alignment', 'int_kind') and not own and rec.kind == 'type':
                continue
            hits.append('%s=%s' % (k, v))
    for p, t in rec.refs:
        k2 = p.rsplit('.', 1)[-1]
        if k2 in ('bound_constant', 'bit_size_constant', 'noexcept_arg', 'size_constant', 'case_value', 'range_end'):
            hits.append('%s->%s' % (p, show(t)))
    interesting = [h for h in hits if not h.startswith('alignment=') or own]
    if rec.kind == 'type' and rec.a.get('ck') == 'tk_array':
        et = [t for p, t in rec.refs if p == 'element_type']
        bc = [t for p, t in rec.refs if p == 'bound_constant']
        print('array %-16s n=%s bound_constant=%s flags=%s' % (
            (unit.type_class(et[0]) if et else '?'), rec.a.get('number_of_elements', '-'),
            show(bc[0]) if bc else 'NULL',
            ','.join(k for k, v in rec.a.items() if v == 'TRUE')))
    elif interesting:
        pos = ildisp.pos_of(rec)
        line = unit.where(pos[0])[1] if pos else '-'
        if own or rec.kind in ('constant', 'exception-specification', 'field'):
            if rec.kind in ('constant',) and rec.a.get('ck') not in ('ck_designator', 'ck_init_repeat'):
                continue
            print('%s line=%s %s' % (rec.kind, line, ' '.join(interesting)))
