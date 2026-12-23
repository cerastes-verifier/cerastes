#!/usr/bin/env python3
# A reader of `--il_display` output: prints the type chain of every variable, field, routine and secondary declaration.
import re
import sys

HDR = re.compile(r'^(?:file-scope|func-scope|[a-z][a-z0-9-]*(?:\([0-9]+\))?) ([a-z0-9_-]+)@([0-9a-f]+)$')
REF = re.compile(r'([a-z0-9_-]+)@([0-9a-f]+)')


def parse(path):
    entries, order, cur, top = {}, [], None, None
    for line in open(path, encoding='utf-8', errors='replace'):
        line = line.rstrip('\n')
        m = HDR.match(line)
        if m:
            cur = {'_kind': m.group(1)}
            key = m.group(1) + '@' + m.group(2)
            entries[key] = cur
            order.append(key)
            top = None
            continue
        if cur is None:
            continue
        if not line.strip():
            cur = None
            continue
        m = re.match(r'^(\s*)([A-Za-z_][A-Za-z0-9_.]*):\s*(.*)$', line)
        if m:
            indent, name, value = len(m.group(1)), m.group(2), m.group(3)
            if indent == 0:
                top = name
                if name in cur:
                    cur[name + '2'] = value
                else:
                    cur[name] = value
            else:
                cur[str(top) + '.' + name] = value
        elif re.match(r'^\s*(file-scope|func-scope)', line) and top and not cur.get(top):
            cur[top] = line.strip()
    return entries, order


def ref(v):
    m = REF.search(v or '')
    return m.group(1) + '@' + m.group(2) if m else None


def name_of(e):
    v = e.get('source_corresp.name', e.get('name', ''))
    m = re.search(r'"(.*)"', v)
    return m.group(1) if m else '?'


def render(ents, v, depth=0):
    k = ref(v)
    if k is None:
        return v.strip() if v else 'NULL'
    e = ents.get(k)
    if e is None:
        m = re.search(re.escape(k.split('@')[1]) + r':\s*(.*)$', v.strip())
        return '«' + (m.group(1) if m else k) + '»'
    if depth > 12:
        return '...'
    kind = e.get('kind', '')
    if kind == 'tk_pointer':
        return 'ptr(' + render(ents, e.get('type_pointed_to'), depth + 1) + ')'
    if kind == 'tk_typeref':
        nm = name_of(e) if 'source_corresp.name' in e else '<unnamed>'
        return 'typeref[' + nm + ' ' + e.get('kind2', '') + '](' + render(ents, e.get('typeref_type'), depth + 1) + ')'
    if kind == 'tk_routine':
        ps = []
        p = ref(e.get('param_type_list'))
        while p:
            pe = ents[p]
            ps.append(render(ents, pe.get('type'), depth + 1))
            p = ref(pe.get('next'))
        return 'ROUTINE{' + k[-5:] + '}(' + render(ents, e.get('return_type'), depth + 1) + '; ' + ', '.join(ps) + ')'
    if kind == 'tk_array':
        return 'array[' + e.get('number_of_elements', '?') + '](' + render(ents, e.get('element_type'), depth + 1) + ')'
    if kind in ('tk_struct', 'tk_union', 'tk_class'):
        return 'struct ' + name_of(e)
    if kind == 'tk_integer':
        return 'int'
    if kind == 'tk_void':
        return 'void'
    return kind


def main():
    ents, order = parse(sys.argv[1])
    for key in order:
        e = ents[key]
        kd = e['_kind']
        if kd == 'variable':
            t = e.get('type')
            out = 'var   ' + name_of(e) + ' : ' + render(ents, t)
            if e.get('declared_type') and ref(e['declared_type']) != ref(t):
                out += '\n          declared_type: ' + render(ents, e['declared_type'])
            out += '   [storage ' + e.get('storage_class', '') + ']'
            print(out)
        elif kd == 'field':
            print('field ' + name_of(e) + ' : ' + render(ents, e.get('type')))
        elif kd == 'routine':
            if name_of(e) not in ('?',):
                print('rout  ' + name_of(e) + '  type:          ' + render(ents, e.get('type')))
                if e.get('declared_type') and ref(e['declared_type']) != ref(e.get('type')):
                    print('          declared_type: ' + render(ents, e['declared_type']))
        elif kd == 'src-seq-secondary-decl':
            ent = e.get('entity', '')
            print('sec   ' + ent.split(':')[-1].strip() + ' line ' + e.get('decl_position.seq', '?') + ' declared_type: ' + render(ents, e.get('declared_type')))
        elif kd == 'param-type':
            pass


main()
