#!/usr/bin/env python3
"""S51 (a) and (b): hand-written Viper for record 0065 items 2-5 (kept in tests/viper-smoke/memory/s51_*.vpr).
Prelude = the emitted prelude of array_one_past.vpr (lines 1-36).  Rows are written as lowering will write them."""
import os, re, sys
kept = open('kept/array_one_past.vpr').read().split('\n')
PRELUDE = '\n'.join(kept[2:36]) + '\n'   # fields, domain, alloc_arr_int (no leading emitted-by comment)
OUT = 'fx'

def lt_row(p):  # lifetime
    return f'assert ({p} != null) ==> (perm(lvloc(block_of({p})).lv) > none)'

def add_rows(dst, base, i, sub=False, named=False, cpp=False, tag=None):
    """dst := base +/- i for a non-named base (null, lifetime, bound-with-one-past rows) or a named array (bound only)."""
    op = '-' if sub else '+'
    off = f'(offset_of({base}) {op} {i})'
    bound = f'!(({off} < 0) || (len(block_of({base})) < {off}))'
    L = []
    t = lambda s, name: s + ('  // ROW' if tag == name else '')
    if named:
        L.append(t('assert ' + bound, 'bound'))
    elif cpp:
        L.append(t(f'assert ({base} == null) ==> ({i} == 0)', 'null'))
        L.append(t(lt_row(base), 'life'))
        L.append(t(f'assert ({base} != null) ==> ' + bound, 'bound'))
    else:
        L.append(t(f'assert {base} != null', 'null'))
        L.append(t(lt_row(base), 'life'))
        L.append(t('assert ' + bound, 'bound'))
    if cpp and not named:
        L.append(f'{dst} := ({base} == null) ? null : loc(block_of({base}), offset_of({base}) {op} {i})')
    else:
        L.append(f'{dst} := loc(block_of({base}), offset_of({base}) {op} {i})')
    return L

def diff_rows(p, q, d, tag=None):
    t = lambda s, name: s + ('  // ROW' if tag == name else '')
    return [t(lt_row(p), 'life'), t(lt_row(q), 'life2'),
            t(f'assert (({p} != null) && ({q} != null)) && (block_of({p}) == block_of({q}))', 'cmp'),
            t(f'assert !(((offset_of({p}) - offset_of({q})) < (-9223372036854775808)) || (9223372036854775807 < (offset_of({p}) - offset_of({q}))))', 'ovf'),
            f'{d} := offset_of({p}) - offset_of({q})']

def order_rows(p, q, tag=None):
    t = lambda s, name: s + ('  // ROW' if tag == name else '')
    return [t(lt_row(p), 'life'), t(lt_row(q), 'life2'),
            t(f'assert (({p} != null) && ({q} != null)) && (block_of({p}) == block_of({q}))', 'cmp')]

def alloc(a, n=4):
    return [f'{a} := alloc_arr_int({n})']

def exit_rows(a, n=4):
    return [f'assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({a}), k).v_int)',
            f'assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({a}), k).d_int)',
            f'assert perm(lvloc(block_of({a})).lv) == write',
            f'exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({a}), k).v_int)',
            f'exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({a}), k).d_int)',
            f'exhale acc(lvloc(block_of({a})).lv)']

def write(name, expect, comment, params, locals_, body, extra_methods=''):
    lines = []
    lines.append('// expect: ' + expect)
    for c in comment:
        lines.append('// ' + c)
    lines.append('// (hand-written spike fixture of record 0065 (draft), not emitted by the tool and not checked by lint_viper.py; no `define`: every row is expanded as lowering will write it; no inhale or assume)')
    text = '\n'.join(lines) + '\n' + PRELUDE
    m = [f'method m({params})' if params else 'method m()']
    pre = [l for l in body if l.startswith('requires ')]
    body = [l for l in body if not l.startswith('requires ')]
    m += ['  ' + r for r in pre]
    m.append('{')
    for v in locals_:
        m.append(f'  var {v}')
    for l in body:
        m.append('  ' + l)
    m.append('}')
    text += '\n' + '\n'.join(m) + '\n' + extra_methods
    if '@ROW' in expect:
        ln = [i + 1 for i, l in enumerate(text.split('\n')) if l.endswith('// ROW')]
        assert len(ln) == 1, (name, ln)
        text = text.replace('@ROW', '@ L%d' % ln[0], 1)
    path = f'{OUT}/s51_{name}.vpr'
    open(path, 'w').write(text)

ERR = 'error assert:assertion.false @ROW'
def ptrs(*names):
    return [f'{n}: Ref' for n in names]

