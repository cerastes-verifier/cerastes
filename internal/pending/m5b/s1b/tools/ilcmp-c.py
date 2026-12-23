#!/usr/bin/env python3
# usage: CPFE_DIR=<build>/bin EDG_TREE=<worktree> ilcmp.py
# For each case below, compiles the program with the completion AFTER the contracts and the program with the completion
# BEFORE them, and compares the --il_display trees of every registered attribute's arguments (node kinds, operations,
# value categories, types with qualifiers, parameter references, routines, constants and their backing expressions;
# no addresses or source positions).  Prints SAME / DIFF per case; --dump prints the trees.
import os, re, subprocess, sys, tempfile

ENV = dict(os.environ, EDG_BASE=os.environ['EDG_TREE'] + '/bases/docker/dev-env/gcc')
BIN = os.environ['CPFE_DIR']


def display(src, cpp, extra):
    with tempfile.TemporaryDirectory() as td:
        name = 'p.cpp' if cpp else 'p.c'
        open(os.path.join(td, name), 'w').write(src)
        cmd = [BIN + ('/cpfe-cp' if cpp else '/cpfe'), '--c++20' if cpp else '--c23', '--il_display'] + extra + [name]
        p = subprocess.run(cmd, capture_output=True, text=True, cwd=td, env=ENV, timeout=300)
    if p.returncode != 0:
        sys.exit('compilation failed:\n' + src + p.stdout[:2000] + p.stderr[:2000])
    return p.stdout


def parse(text):
    blocks = {}
    for chunk in re.split(r'\n\n+', text):
        lines = chunk.strip('\n').split('\n')
        m = re.match(r'(?:[\w-]+ )*?([\w-]+)@([0-9a-f]+)', lines[0])
        if not m:
            continue
        fields = {}
        last = None
        for line in lines[1:]:
            f = re.match(r'\s*([\w.]+):\s*(.*)$', line)
            if f:
                last = f.group(1)
                fields.setdefault(last, f.group(2))
            elif last and not fields[last]:
                # a value on the line after its field name
                fields[last] = line.strip()
        blocks[m.group(2)] = (m.group(1), fields)
    return blocks


def ref(value):
    m = re.search(r'@([0-9a-f]+)', value or '')
    return m.group(1) if m else None


def text_of(value):
    m = re.search(r'"(.*)"', value or '')
    return m.group(1) if m else (value or '')


def tag_name(value):
    # "file-scope type@abc: struct w" -> "struct w"
    return value.split(': ', 1)[1] if ': ' in value else ''


def type_tree(blocks, value, seen=()):
    a = ref(value)
    if a is None or a not in blocks:
        return tag_name(value or '') or (value or 'NULL')
    kind, f = blocks[a]
    tk = f.get('kind', '?')
    name = text_of(f.get('name', ''))
    if a in seen:
        return 'rec ' + name
    seen = seen + (a,)
    if tk == 'tk_pointer':
        r = ('ref ' if f.get('is_reference') == 'TRUE' else 'ptr ') + type_tree(blocks, f.get('type_pointed_to'), seen)
    elif tk == 'tk_typeref':
        r = '%s typeref(%s) %s' % (f.get('qualifiers', ''), name, type_tree(blocks, f.get('typeref_type'), seen))
    elif tk in ('tk_struct', 'tk_class', 'tk_union'):
        r = '%s %s size %s' % (tk, name, f.get('size', '?'))
    elif tk == 'tk_integer':
        r = 'int %s %s' % (f.get('int_kind', ''), name)
    elif tk == 'tk_routine':
        r = 'fn -> ' + type_tree(blocks, f.get('return_type'), seen)
    else:
        r = tk + ' ' + name
    return r


def name_of(blocks, value):
    return tag_name(value or '')


def const_tree(blocks, value, depth):
    a = ref(value)
    if a is None or a not in blocks:
        return value
    _, f = blocks[a]
    out = 'constant %s : %s' % (f.get('kind', ''), type_tree(blocks, f.get('type')))
    if ref(f.get('expr')):
        out += '\n' + '  ' * (depth + 1) + 'backing:\n' + node_tree(blocks, f['expr'], depth + 2)
    return out


def node_tree(blocks, value, depth):
    a = ref(value)
    if a is None or a not in blocks:
        return '  ' * depth + str(value)
    _, f = blocks[a]
    head = [f.get('kind', '?')]
    for k in ('operation.kind', 'is_lvalue', 'is_xvalue', 'volatile_fetch', 'param_ref.param_num', 'param_ref.levels_up'):
        if k in f:
            head.append('%s=%s' % (k, f[k]))
    if 'routine' in f:
        head.append('routine=' + name_of(blocks, f['routine']))
    if 'variable' in f:
        head.append('variable=' + name_of(blocks, f['variable']))
    head.append('type=' + type_tree(blocks, f.get('type')))
    if 'orig_lvalue_type' in f:
        head.append('orig=' + type_tree(blocks, f['orig_lvalue_type']))
    out = '  ' * depth + ' '.join(head)
    if 'constant' in f:
        out += '\n' + '  ' * (depth + 1) + const_tree(blocks, f['constant'], depth + 1)
    op = ref(f.get('operands'))
    while op is not None and op in blocks:
        out += '\n' + node_tree(blocks, '@' + op, depth + 1)
        op = ref(blocks[op][1].get('next'))
    return out


def trees(text):
    blocks = parse(text)
    out = []
    for a, (kind, f) in blocks.items():
        if kind != 'attribute' or f.get('kind') != 'registered':
            continue
        t = [text_of(f.get('name', ''))]
        arg = ref(f.get('arguments'))
        while arg is not None and arg in blocks:
            g = blocks[arg][1]
            if ref(g.get('expr')):
                t.append(node_tree(blocks, g['expr'], 1))
            else:
                t.append('  arg ' + g.get('kind', '') + ' ' + text_of(g.get('token', '')))
            arg = ref(g.get('next'))
        out.append('\n'.join(t))
    return sorted(out)


O = 'extern "C" bool owns(...) noexcept;\n'
C = '_Bool owns(...);\n'
# (name, c++?, options, prelude, contracts, completion, expected)
CASES = [
    ('c function', False, [], C + 'struct w;\n', 'void f(struct w *p) [[edg::r_place(owns(*p))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c typedef', False, [], C + 'struct w;\n', 'typedef void cb(struct w *p) [[edg::r_tplace(owns(*p))]];\ncb *g;\n', 'struct w { void *c; int n; };\n', 'SAME'),
    ('c !, &&, ||, ?:, nested call, parentheses', False, [], C + 'struct w;\n', 'void f(struct w *p, int k) [[edg::r_place(!owns(*p) && (k ? owns((*p)) : 0) && owns(owns(*p), 1))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c **pp and a cast', False, [], C + 'struct w;\n', 'void f(struct w **pp, void *v) [[edg::r_place(owns(**pp) && owns(*(struct w *)v))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c const and volatile', False, [], C + 'struct w;\n', 'void f(const struct w *c, volatile struct w *v, const volatile struct w *cv) [[edg::r_place(owns(*c) && owns(*v) && owns(*cv))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c _Atomic and restrict', False, [], C + 'struct w;\n', 'void f(_Atomic struct w *a, struct w *restrict r) [[edg::r_place(owns(*a) && owns(*r))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c union', False, [], C + 'union u;\n', 'void f(union u *p) [[edg::r_place(owns(*p))]];\n', 'union u { int a; float b; };\n', 'SAME'),
    ('c result', False, [], C + 'struct w;\n', 'struct w *f(void) [[edg::r_place_post(r, owns(*r))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c list of two', False, [], C + 'struct w;\n', 'void f(struct w *p, struct w *q) [[edg::r_place_list(owns(*p), owns(*q))]];\n', 'struct w { int n; };\n', 'SAME'),
    ('c empty structure (GNU)', False, ['--gnu_version=150000'], C + 'struct e;\n', 'void f(struct e *p) [[edg::r_place(owns(*p))]];\n', 'struct e {};\n', 'SAME'),
    ('c empty structure (clang)', False, ['--clang_version=210108'], C + 'struct e;\n', 'void f(struct e *p) [[edg::r_place(owns(*p))]];\n', 'struct e {};\n', 'SAME'),
    ('c cast of a compound literal address (GNU)', False, ['--gnu_version=150000'], C + 'struct w;\n', 'void f(void) [[edg::r_place(owns(*(struct w *)&(int){0}))]];\n', 'struct w { int n; };\n', 'SAME'),
]

failed = 0
for name, cpp, extra, prelude, contracts, completion, expected in CASES:
    before = trees(display(prelude + contracts + completion, cpp, extra))
    after = trees(display(prelude + completion + contracts, cpp, extra))
    assert before and all('operation' in t for t in before), (name, before)
    got = 'SAME' if before == after else 'DIFF'
    failed += got != expected
    print('%-48s %s%s (%d attributes)' % (name, got, '' if got == expected else ' UNEXPECTED', len(before)))
    if '--dump' in sys.argv or got != expected:
        print('--- contract before the completion\n' + '\n'.join(before) + '\n--- after\n' + '\n'.join(after))
# Negative control of the script: a different operand differs.
a = trees(display(C + 'struct w { int n; };\nvoid f(struct w *p, struct w *q) [[edg::r_place(owns(*p))]];\n', False, []))
b = trees(display(C + 'struct w { int n; };\nvoid f(struct w *p, struct w *q) [[edg::r_place(owns(*q))]];\n', False, []))
got = 'SAME' if a == b else 'DIFF'
failed += got != 'DIFF'
print('%-48s %s' % ('c negative control', got))
print('unexpected:', failed)
