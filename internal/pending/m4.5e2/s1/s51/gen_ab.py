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

# ---------- (a) item 2: p + i, p - i
A = alloc('a')
def refs(*n): return ptrs(*n)
write('a_add_sub', 'verified',
      ['S51 (a), record 0065 item 2: p = a + 1 (a named array: the bound row only), q = p + 2 (a pointer local: null, lifetime, then the bound row with one past the end allowed), r = q - 3 (exact subtraction: offset 0), e = a + 4 (one past the end is formed).',
       'int a[4]; int *p = a + 1; int *q = p + 2; int *r = q - 3; int *e = a + 4;'],
      '', refs('a', 'p', 'q', 'r', 'e'),
      A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'p', '2') + add_rows('r', 'q', '3', sub=True)
      + add_rows('e', 'a', '4', named=True) + ['assert r == a', 'assert q == loc(block_of(a), 3)', 'assert offset_of(e) == len(block_of(a))'])
write('a_add_named_past_fail', ERR,
      ['S51 (a) twin: int *s = a + 5 over int a[4]: the bound row fails (one past the end is 4); nothing else is reported on the path.'],
      '', refs('a', 's'), A + add_rows('s', 'a', '5', named=True, tag='bound'))
write('a_add_ptr_past_fail', ERR,
      ['S51 (a) twin: p = a + 1; q = p + 4 (offset 5 of a 4-element block): the bound row of a pointer local fails.'],
      '', refs('a', 'p', 'q'), A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'p', '4', tag='bound'))
write('a_sub_before_fail', ERR,
      ['S51 (a) twin: p = a + 1; q = p - 2 (offset -1): the bound row fails on its lower bound.'],
      '', refs('a', 'p', 'q'), A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'p', '2', sub=True, tag='bound'))
write('a_add_null_fail', ERR,
      ['S51 (a) twin (C): p = NULL; q = p + 0: the null row ("adds to p, which may be null") fails.'],
      '', refs('p', 'q'), ['p := null'] + add_rows('q', 'p', '0', tag='null'))
write('a_add_dead_fail', ERR,
      ['S51 (a) twin: p = a + 1 outlives a (the scope exit consumed the block and its liveness cell); q = p + 1: the null row passes and the lifetime row fails.'],
      '', refs('a', 'p', 'q'), A + add_rows('p', 'a', '1', named=True) + exit_rows('a') + add_rows('q', 'p', '1', tag='life'))
write('a_sub_unsigned', 'verified',
      ['S51 (a), item 2 ("exact subtraction, never a negation"): p - i with an unsigned i (a parameter, 0 <= i <= 2): offset 2 - i is 0 or more.',
       'int a[4]; unsigned i (i <= 2); int *p = a + 2; int *q = p - i;'],
      'i: Int', refs('a', 'p', 'q'), ['requires 0 <= i && i <= 2'] + A + add_rows('p', 'a', '2', named=True) + add_rows('q', 'p', 'i', sub=True))
write('a_sub_unsigned_fail', ERR,
      ['S51 (a) twin: the same with i <= 3: p - 3 is offset -1, the bound row fails (an unsigned operand is read as its value).'],
      'i: Int', refs('a', 'p', 'q'), ['requires 0 <= i && i <= 3'] + A + add_rows('p', 'a', '2', named=True) + add_rows('q', 'p', 'i', sub=True, tag='bound'))

# item 3: *(p + i) is p[i]
def init_all(a, vals):
    L = []
    for k, v in enumerate(vals):
        L.append(f'assert !(((offset_of({a}) + {k}) < 0) || (len(block_of({a})) <= (offset_of({a}) + {k})))')
        L.append(f'loc(block_of({a}), offset_of({a}) + {k}).v_int := {v}')
        L.append(f'loc(block_of({a}), offset_of({a}) + {k}).d_int := true')
    return L
write('a_deref_add_past_fail', ERR,
      ['S51 (a), item 3: *(a + 4) over int a[4] is a[4]: the bound row of the place (len <= off, no one past the end) fails: out-of-bounds, as record 0059 item 4.'],
      '', refs('a'), A + ['assert !(((offset_of(a) + 4) < 0) || (len(block_of(a)) <= (offset_of(a) + 4)))  // ROW'])
def deref(q, v, tag=None):
    t = lambda s, name: s + ('  // ROW' if tag == name else '')
    return [f'assert {q} != null', lt_row(q),
            t(f'assert perm(loc(block_of({q}), offset_of({q})).v_int) > none', 'perm'),
            f'assert loc(block_of({q}), offset_of({q})).d_int',
            f'{v} := loc(block_of({q}), offset_of({q})).v_int']
write('a_deref_ok', 'verified',
      ['S51 (a), item 3: q = a + 3 (the last element); *q reads it (null, liveness, permission and flag rows; no bound row for a plain *q) and gets 4.'],
      '', refs('a', 'q') + ['v: Int'], A + init_all('a', [1, 2, 3, 4]) + add_rows('q', 'a', '3', named=True) + deref('q', 'v') + ['assert v == 4'])
write('a_deref_one_past_fail', ERR,
      ['S51 (a), item 3 ("a plain *p keeps its rows"): q = a + 4 is formed (one past the end); *q: its null and liveness rows pass and the permission row fails (permission).'],
      '', refs('a', 'q') + ['v: Int'], A + init_all('a', [1, 2, 3, 4]) + add_rows('q', 'a', '4', named=True) + deref('q', 'v', tag='perm'))

# ---------- (a) item 4: p - q
write('a_diff', 'verified',
      ['S51 (a), record 0065 item 4: p - q: lifetime for each operand, the one-object row (pointer-comparison), the overflow row for the result type (long), value offset_of(p) - offset_of(q).',
       'int a[4]; int *p = a + 1; int *q = a + 3; long d = p - q; d == -2; and q - p == 2'],
      '', refs('a', 'p', 'q') + ['d: Int', 'e: Int'],
      A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'a', '3', named=True) + diff_rows('p', 'q', 'd') + diff_rows('q', 'p', 'e')
      + ['assert d == -2', 'assert e == 2'])
write('a_diff_two_arrays_fail', ERR,
      ['S51 (a) twin: p into a, q into another array b: the one-object row (pointer-comparison) fails; the lifetime rows pass.'],
      '', refs('a', 'b', 'p', 'q') + ['d: Int'],
      A + alloc('b') + add_rows('p', 'a', '1', named=True) + add_rows('q', 'b', '1', named=True) + diff_rows('p', 'q', 'd', tag='cmp'))
write('a_diff_null_fail', ERR,
      ['S51 (a) twin: q = NULL: the one-object row (both non-null) fails; p - NULL is no difference of two pointers.'],
      '', refs('a', 'p', 'q') + ['d: Int'],
      A + add_rows('p', 'a', '1', named=True) + ['q := null'] + diff_rows('p', 'q', 'd', tag='cmp'))
write('a_diff_dead_fail', ERR,
      ['S51 (a) twin: p points into a live array b, q into an array a whose scope has ended: the lifetime row of q fails (the row of p passes).'],
      '', refs('a', 'b', 'p', 'q') + ['d: Int'],
      A + alloc('b') + add_rows('p', 'b', '1', named=True) + add_rows('q', 'a', '3', named=True) + exit_rows('a') + diff_rows('p', 'q', 'd', tag='life2'))
write('a_diff_overflow_fail', ERR,
      ['S51 (a) twin: p and q parameters in one block (the statement p <= q && q <= p + n would give it) with q <= p (one side of the row can then fail only) and len(block_of(p)) unbounded: the result row (overflow, ptrdiff_t) fails. (With both orders open Silicon reports each side of the row: two errors on one line.)'],
      'p: Ref, q: Ref', [] + ['d: Int'],
      ['requires p != null && q != null && block_of(p) == block_of(q) && offset_of(q) <= offset_of(p)', 'requires acc(lvloc(block_of(p)).lv, wildcard)',
       'requires (p == loc(block_of(p), offset_of(p))) && 0 <= offset_of(p) && offset_of(p) <= len(block_of(p))',
       'requires (q == loc(block_of(q), offset_of(q))) && 0 <= offset_of(q) && offset_of(q) <= len(block_of(q))']
      + diff_rows('p', 'q', 'd', tag='ovf'))
write('a_diff_overflow_ok', 'verified',
      ['S51 (a): the same with len(block_of(p)) <= 1000000 in the precondition: the overflow row holds (no vacuity: the twin above has the same shape).'],
      'p: Ref, q: Ref', ['d: Int'],
      ['requires p != null && q != null && block_of(p) == block_of(q) && offset_of(q) <= offset_of(p) && len(block_of(p)) <= 1000000', 'requires acc(lvloc(block_of(p)).lv, wildcard)',
       'requires (p == loc(block_of(p), offset_of(p))) && 0 <= offset_of(p) && offset_of(p) <= len(block_of(p))',
       'requires (q == loc(block_of(q), offset_of(q))) && 0 <= offset_of(q) && offset_of(q) <= len(block_of(q))']
      + diff_rows('p', 'q', 'd') + ['assert 0 <= d && d <= 1000000'])

# ---------- (a) item 5: ordering
write('a_order', 'verified',
      ['S51 (a), record 0065 item 5: p < q: lifetime for each operand, the one-object row (pointer-comparison), the value the comparison of the offsets (all four operators).',
       'int a[4]; int *p = a + 1; int *q = a + 3; p < q, p <= q, !(p > q), !(p >= q), q > p, !(q < p), p <= p'],
      '', refs('a', 'p', 'q') + ['x1: Bool', 'x2: Bool', 'x3: Bool', 'x4: Bool', 'x5: Bool'],
      A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'a', '3', named=True)
      + order_rows('p', 'q') + ['x1 := offset_of(p) < offset_of(q)', 'x2 := offset_of(p) <= offset_of(q)', 'x3 := offset_of(p) > offset_of(q)', 'x4 := offset_of(p) >= offset_of(q)']
      + order_rows('p', 'p') + ['x5 := offset_of(p) <= offset_of(p)']
      + ['assert x1 && x2 && !x3 && !x4 && x5'])
write('a_order_two_arrays_fail', ERR,
      ['S51 (a) twin: p < q with p into a and q into b: the one-object row (pointer-comparison) fails.'],
      '', refs('a', 'b', 'p', 'q') + ['x: Bool'],
      A + alloc('b') + add_rows('p', 'a', '1', named=True) + add_rows('q', 'b', '1', named=True) + order_rows('p', 'q', tag='cmp') + ['x := offset_of(p) < offset_of(q)'])
write('a_order_null_fail', ERR,
      ['S51 (a) twin (the front end accepts p < NULL in both modes; item 5 rejects it in the encoder, so this row is the one a non-constant null would reach): q null: the one-object row fails.'],
      '', refs('a', 'p', 'q') + ['x: Bool'],
      A + add_rows('p', 'a', '1', named=True) + ['q := null'] + order_rows('p', 'q', tag='cmp') + ['x := offset_of(p) < offset_of(q)'])
write('a_order_dead_fail', ERR,
      ['S51 (a) twin: p < q after the array ended: the lifetime row of p fails.'],
      '', refs('a', 'p', 'q') + ['x: Bool'],
      A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'a', '3', named=True) + exit_rows('a') + order_rows('p', 'q', tag='life') + ['x := offset_of(p) < offset_of(q)'])
write('a_order_value_fail', ERR,
      ['S51 (a) twin: the value of p < q is the comparison of the offsets and no more: asserting q < p for p = a + 1, q = a + 3 fails at the assertion (the value is not vacuous).'],
      '', refs('a', 'p', 'q') + ['x: Bool'],
      A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'a', '3', named=True) + order_rows('q', 'p') + ['x := offset_of(q) < offset_of(p)', 'assert x  // ROW'])
write('a_vacuity_fail', ERR,
      ['S51 (a) vacuity: the code of a_diff and a_order followed by assert false: reported, exactly once (the rows are not contradictory).'],
      '', refs('a', 'p', 'q') + ['d: Int', 'x: Bool'],
      A + add_rows('p', 'a', '1', named=True) + add_rows('q', 'a', '3', named=True) + diff_rows('p', 'q', 'd') + order_rows('p', 'q')
      + ['x := offset_of(p) < offset_of(q)', 'assert false  // ROW'])
