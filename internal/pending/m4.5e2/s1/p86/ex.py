#!/usr/bin/env python3
"""Compact expression trees from an il_display listing (prints what il_display prints, nothing else).
Usage: ex.py file.il [line-from line-to]   -> for every executable expression statement and every dynamic
initializer in function scope, `L<line>: <tree>`; trees: kind(operands){type} with flags (L lvalue, g generated)."""
import re, sys
text = open(sys.argv[1]).read().split('\n')
entries = {}
order = []
hdr = re.compile(r'^(\S+(?:-\S+)?) ([a-zA-Z_][\w-]*)@([0-9a-f]+)(.*)$')
cur = None
i = 0
prev_blank = True
for ln in text:
    if ln == '':
        prev_blank = True
        continue
    m = hdr.match(ln) if prev_blank and not ln.startswith(' ') else None
    if m and ':' not in ln.split('@')[0]:
        cur = {'_scope': m.group(1), '_kind': m.group(2), '_addr': m.group(3), '_name': m.group(4)}
        entries[m.group(3)] = cur
        order.append(m.group(3))
        prev_blank = False
        key = None
        continue
    prev_blank = False
    if cur is None:
        continue
    m2 = re.match(r'^([A-Za-z_][\w.]*):\s*(.*)$', ln)
    if m2 and not ln.startswith(' '):
        key = m2.group(1)
        cur[key] = m2.group(2)
    elif ln.startswith(' ') and key is not None and not cur.get(key):
        cur[key] = ln.strip()

def ref(v):
    if v is None:
        return None, ''
    m = re.match(r'^\S+ [\w-]+@([0-9a-f]+)(?::\s*(.*))?$', v)
    if m:
        return m.group(1), (m.group(2) or '')
    return None, v

def ty(e):
    a, t = ref(e.get('type'))
    return t

def tree(addr, depth=0):
    e = entries.get(addr)
    if e is None:
        return '?' + str(addr)
    k = e.get('kind', '?')
    flags = ''
    if e.get('is_lvalue') == 'TRUE': flags += 'L'
    if e.get('compiler_generated') == 'TRUE': flags += 'g'
    if e.get('is_parenthesized') == 'TRUE': flags += 'p'
    t = ty(e)
    suffix = '{%s%s}' % (t, (':' + flags) if flags else '')
    if k == 'enk_operation':
        ops = []
        a, _ = ref(e.get('operands'))
        while a:
            ops.append(tree(a, depth + 1))
            a, _ = ref(entries[a].get('next'))
        extra = ''
        if 'cast_kind' in e: extra = ' ' + e['cast_kind']
        return '%s%s(%s)%s' % (e['operation.kind'].replace('eok_', ''), extra, ', '.join(ops), suffix)
    if k == 'enk_variable':
        return 'var %s%s' % (ref(e.get('variable'))[1], suffix)
    if k == 'enk_constant':
        c, txt = ref(e.get('constant'))
        ce = entries.get(c, {})
        return 'const[%s %s]%s' % (ce.get('kind', '?').replace('ck_', ''), ce.get('integer_value', txt), suffix) if ce.get('kind') != 'ck_address' else 'const[addr %s]%s' % (txt, suffix)
    if k == 'enk_field':
        return 'field %s%s' % (ref(e.get('field'))[1], suffix)
    if k == 'enk_routine':
        return 'routine %s%s' % (ref(e.get('routine'))[1], suffix)
    if k == 'enk_call' or k == 'enk_temp_init':
        return '%s%s' % (k, suffix)
    return '%s%s' % (k, suffix)

def top(addr):
    e = entries[addr]
    return int(e.get('position.seq', '0') or 0)

lo, hi = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (0, 10**9)
out = []
for a in order:
    e = entries[a]
    if e['_scope'] != 'func-scope':
        continue
    if e['_kind'] == 'statement' and e.get('kind') == 'stmk_expr':
        x, _ = ref(e.get('expr'))
        out.append((top(x), tree(x)))
    elif e['_kind'] == 'dynamic-init' and e.get('kind') == 'dik_expression':
        x, _ = ref(e.get('expression'))
        v = ref(e.get('variable'))[1]
        out.append((top(x), 'init %s: %s' % (v, tree(x))))
    elif e['_kind'] == 'dynamic-init' and e.get('kind') == 'dik_constant':
        c, txt = ref(e.get('constant'))
        out.append((int(entries[ref(e.get('variable'))[0]]['source_corresp'] and 0), 'init %s: FOLDED constant %s' % (ref(e.get('variable'))[1], txt)))
    elif e['_kind'] == 'statement' and e.get('kind') in ('stmk_return', 'stmk_if', 'stmk_while', 'stmk_for'):
        for key in ('expr', 'condition'):
            if key in e:
                x, _ = ref(e.get(key))
                if x: out.append((int(e.get('position.seq', '0')), '%s %s: %s' % (e['kind'], key, tree(x))))
for ln, t in sorted(out, key=lambda p: p[0]):
    if lo <= ln <= hi:
        print('L%d: %s' % (ln, t))

# attributes (cerastes annotations): print each registered attribute's expression arguments
if len(sys.argv) > 4 and sys.argv[4] == 'attrs' or (len(sys.argv) > 2 and sys.argv[2] == 'attrs'):
    for a in order:
        e = entries[a]
        if e['_kind'] != 'attribute' or e.get('kind') != 'registered':
            continue
        name = ref(e.get('name'))[1].strip('"')
        ns = ref(e.get('namespace_name'))[1].strip('"')
        if ns != 'cerastes':
            continue
        args = []
        x, _ = ref(e.get('arguments'))
        while x:
            ae = entries[x]
            if ae.get('kind') == 'expression':
                ex, _ = ref(ae.get('expr'))
                args.append(tree(ex))
            else:
                args.append('<%s>' % ae.get('kind'))
            x, _ = ref(ae.get('next'))
        print('L%s: [[cerastes::%s]] %s' % (e.get('position.seq'), name, ' ; '.join(args)))
