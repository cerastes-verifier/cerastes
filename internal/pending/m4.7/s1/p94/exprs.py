#!/usr/bin/env python3
# Prints the expression trees of an --il_display file: every expr-node that is no operand of another, and every constant
# used as an initializer, with its source line.
import importlib.util
import re
import sys

spec = importlib.util.spec_from_file_location('ilread', sys.argv[2])
il = importlib.util.module_from_spec(spec)
sys.argv_saved = sys.argv
spec.loader.exec_module(il) if False else None


def load(path):
    src = open(path).read().replace('\nmain()\n', '\n')
    ns = {}
    exec(compile(src, path, 'exec'), ns)
    return ns


ns = load(sys.argv[2])
ents, order = ns['parse'](sys.argv[1])
ref, name_of = ns['ref'], ns['name_of']

FLAGS = ('compiler_generated', 'implicit', 'result_is_not_used', 'is_parenthesized', 'was_parenthesized',
         'operation.compiler_generated', 'is_lvalue', 'is_pack_expansion', 'from_folded', 'reference_to')


def tname(v):
    k = ref(v)
    if not k:
        return '?'
    m = re.search(re.escape(k.split('@')[1]) + r':\s*(.*)$', v.strip())
    return m.group(1) if m else ns['render'](ents, v)


def cons(k):
    c = ents.get(k)
    if c is None:
        return k
    out = c.get('kind', '?')
    for f in ('variant', 'integer_value', 'value', 'address.kind', 'address.variant.routine', 'address.variant.variable',
              'address.routine', 'address.variable', 'address_kind', 'routine', 'variable', 'is_null_pointer_constant',
              'null_pointer_constant', 'implicit_cast', 'from_nullptr', 'is_nullptr_constant', 'ptr_to_member'):
        if f in c:
            out += ' ' + f + '=' + c[f].split(': ')[-1].strip()
    out += ' type=' + tname(c.get('type'))
    return out


def expr(k, depth=0):
    e = ents.get(k)
    if e is None:
        return '  ' * depth + k
    kind = e.get('kind', '?')
    line = '  ' * depth + kind
    if kind == 'enk_operation':
        line += ' ' + e.get('operation.kind', '?')
    if kind == 'enk_variable':
        v = ref(e.get('variable'))
        line += ' ' + (name_of(ents[v]) if v in ents else '?')
    if kind == 'enk_routine':
        r = ref(e.get('routine.ptr') or e.get('routine'))
        line += ' ' + (name_of(ents[r]) if r in ents else (e.get('routine.ptr') or e.get('routine') or '?').split(': ')[-1])
    if kind == 'enk_constant':
        c = ref(e.get('constant') or e.get('constant.ptr'))
        line += ' {' + cons(c) + '}' if c else ''
    if kind == 'enk_address_of' or kind == 'enk_field':
        line += ' ' + str({x: y for x, y in e.items() if x.startswith('field') or x.startswith('address')})
    line += ' : ' + tname(e.get('type'))
    for f in FLAGS:
        if e.get(f) == 'TRUE':
            line += ' [' + f + ']'
    out = [line]
    if kind == 'enk_constant':
        cc = ref(e.get('constant') or e.get('constant.ptr'))
        x = ref(ents[cc].get('expr')) if cc in ents else None
        if x and x != k:
            out.append('  ' * (depth + 1) + '<constant.expr>')
            out.append(expr(x, depth + 2))
    op = ref(e.get('operands') or e.get('operation.operands'))
    while op:
        out.append(expr(op, depth + 1))
        op = ref(ents[op].get('next')) if op in ents else None
    return '\n'.join(out)



def constant(k, depth=0):
    c = ents.get(k)
    pad = '  ' * depth
    if c is None:
        return pad + k
    kind = c.get('kind', '?')
    line = pad + 'const ' + kind
    for f in ('address.kind', 'routine', 'variable', 'integer_value', 'address.offset', 'implicit_cast', 'subobject_path'):
        if f in c and c[f] != 'NULL' and not (f == 'address.offset' and c[f] == '0'):
            line += ' ' + f + '=' + c[f].split(': ')[-1]
    line += ' : ' + tname(c.get('type'))
    extra = [f for f in c if f in ('null_pointer_constant_ruled_out', 'from_nullptr', 'is_nullptr_constant', 'nonstandard_null_pointer_constant')]
    for f in extra:
        line += ' [' + f + '=' + c[f] + ']'
    out = [line]
    x = ref(c.get('expr'))
    if x:
        out.append(pad + '  from expr:')
        out.append(expr(x, depth + 2))
    child = ref(c.get('first_constant'))
    while child:
        out.append(constant(child, depth + 1))
        child = ref(ents[child].get('next')) if child in ents else None
    return '\n'.join(out)


def dinit(k, depth=0):
    d = ents.get(k)
    pad = '  ' * depth
    out = [pad + 'dynamic-init ' + d.get('kind', '?')]
    if ref(d.get('constant')):
        out.append(constant(ref(d['constant']), depth + 1))
    for f in ('expression', 'expr'):
        if ref(d.get(f)):
            out.append(expr(ref(d[f]), depth + 1))
    return '\n'.join(out)


def vname(v):
    r = ref(v)
    return name_of(ents[r]) if r in ents else '?'


print('#### static initializers of variables')
for key in order:
    e = ents[key]
    if e['_kind'] == 'variable' and e.get('init_kind') == 'initk_static' and ref(e.get('constant')):
        print('== ' + name_of(e) + ' line ' + e.get('source_corresp.decl_position.seq', '?'))
        print(constant(ref(e['constant']), 1))
print('#### static local initializers')
for key in order:
    e = ents[key]
    if e['_kind'] == 'local-static-variable-init':
        print('== ' + vname(e.get('variable')) + ' ' + e.get('init_kind', '?'))
        if ref(e.get('constant')):
            print(constant(ref(e['constant']), 1))
        if ref(e.get('dynamic_init')):
            print(dinit(ref(e['dynamic_init']), 1))
print('#### statements')
stmts = [e for k, e in ((k, ents[k]) for k in order) if e['_kind'] == 'statement' and e.get('kind') in ('stmk_return', 'stmk_expr', 'stmk_init', 'stmk_if')]
stmts.sort(key=lambda e: (int(e.get('position.seq', 0)), int(e.get('position.column', 0))))
for e in stmts:
    head = '== line ' + e.get('position.seq', '?') + ' col ' + e.get('position.column', '?') + ' ' + e['kind']
    body = []
    if ref(e.get('expr')):
        body.append(expr(ref(e['expr']), 1))
    if ref(e.get('dynamic_init')):
        d = ents[ref(e['dynamic_init'])]
        head += ' ' + vname(d.get('variable'))
        body.append(dinit(ref(e['dynamic_init']), 1))
    print(head)
    print('\n'.join(body))
