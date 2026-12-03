#!/usr/bin/env python3
"""File-scope variable initializers from an il_display listing: for each variable whose name is given (or all), print the
initializer constant: kind, and for ck_address the address kind, base, byte offset and subobject path steps; aggregates recursively."""
import re, sys
text = open(sys.argv[1]).read().split('\n')
ents = {}
cur = None
prev_blank = True
key = None
hdr = re.compile(r'^(\S+(?:-\S+)?) ([a-zA-Z_][\w-]*)@([0-9a-f]+)(.*)$')
for ln in text:
    if ln == '':
        prev_blank = True; continue
    m = hdr.match(ln) if prev_blank and not ln.startswith(' ') else None
    if m:
        cur = {'_scope': m.group(1), '_kind': m.group(2), '_name': m.group(4)}
        ents[m.group(3)] = cur; prev_blank = False; key = None; continue
    prev_blank = False
    if cur is None: continue
    mn = re.match(r'^  name:\s+file-scope id-name@[0-9a-f]+: "(\w+)"', ln)
    if mn: cur['_nm'] = mn.group(1)
    m2 = re.match(r'^([A-Za-z_][\w.]*):\s*(.*)$', ln)
    if m2 and not ln.startswith(' '):
        key = m2.group(1); cur[key] = m2.group(2)
    elif ln.startswith(' ') and key is not None and not cur.get(key):
        cur[key] = ln.strip()
def ad(v):
    m = re.match(r'\S+ [\w-]+@([0-9a-f]+)(?::\s*(.*))?$', v or '')
    return (m.group(1), m.group(2) or '') if m else (None, v or '')
def cname(a): return ad(a)[1]
def const(addr, ind=0):
    c = ents[addr]; k = c.get('kind', '?')
    pre = '  ' * ind
    if k == 'ck_address':
        steps = []
        sp, _ = ad(c.get('subobject_path'))
        while sp:
            e = ents[sp]
            steps.append('%s%s' % (e.get('kind', '?'), ('[%s]' % e['index']) if 'index' in e else (' field ' + cname(e['field']) if 'field' in e else '')))
            sp, _ = ad(e.get('next'))
        base = c.get('variable') or c.get('routine') or c.get('constant') or ''
        return pre + 'ck_address %s base=%s offset=%s path=[%s]' % (c.get('address.kind'), cname(base) if base else '', c.get('address.offset'), ', '.join(steps))
    if k == 'ck_integer':
        return pre + 'ck_integer %s' % c.get('integer_value')
    if k == 'ck_aggregate':
        out = [pre + 'ck_aggregate (braces=%s)' % c.get('explicit_braces_on_aggregate')]
        ea, _ = ad(c.get('constant_list') or c.get('first_element'))
        # elements: a list of constants through 'next'
        e0, _ = ad(c.get('first_constant'))
        while e0:
            out.append(const(e0, ind + 1)); e0, _ = ad(ents[e0].get('next'))
        return '\n'.join(out)
    return pre + k
names = set(sys.argv[2:])
for a, e in ents.items():
    if e['_scope'] == 'file-scope' and e['_kind'] == 'variable':
        sc = e.get('source_corresp', '')
        nm = None
        # name is on the source_corresp: pull from the id-name reference line of the raw text
        pass
import itertools
# find variables by raw name lookup
raw = '\n'.join(text)
for a, e in ents.items():
    if e['_kind'] != 'variable' or e['_scope'] != 'file-scope': continue
    nm = e.get('_nm')
    if not nm: continue
    if names and nm not in names: continue
    if e.get('init_kind') in ('initk_none', None): 
        continue
    st, _ = ad(e.get('static') or e.get('initializer'))
    print('%s: init_kind=%s' % (nm, e.get('init_kind')), end=' ')
    for key in ('constant', 'static'):
        v = e.get(key)
        if v:
            x, _ = ad(v)
            if x and ents[x]['_kind'] in ('constant', 'static-init', 'dynamic-init'):
                if ents[x]['_kind'] == 'constant': print(); print(const(x, 1))
                else:
                    print(); 
                    c, _ = ad(ents[x].get('constant'))
                    if c: print(const(c, 1))
                    else: print('  ', {k: v for k, v in ents[x].items() if not k.startswith('_')})

for a, e in ents.items():
    if e['_kind'] == 'local-static-variable-init':
        v = ad(e.get('variable'))[1]
        c, _ = ad(e.get('constant'))
        print('static local %s: %s' % (v, e.get('kind')))
        if c: print(const(c, 1))
        else: print('  ', {k: x for k, x in e.items() if not k.startswith('_')})
