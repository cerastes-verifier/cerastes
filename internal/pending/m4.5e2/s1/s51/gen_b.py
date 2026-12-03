exec(open('gen_ab_head.py').read())
import re
OUT = 'fx_b'
os.makedirs(OUT, exist_ok=True)
def writeb(name, expect, comment, params, locals_, body):
    global OUT
    write(name, expect, comment, params, locals_, body)

def rng_requires(p, n, amt=None):
    a = f', {amt}' if amt else ''
    return [f'requires {p} != null && (offset_of({p}) + {n}) <= len(block_of({p})) && ({p} == loc(block_of({p}), offset_of({p}))) && 0 <= offset_of({p})',
            f'requires acc(lvloc(block_of({p})).lv, wildcard)',
            f'requires forall k: Int :: {{ loc(block_of({p}), k) }} ((offset_of({p}) <= k) && (k < (offset_of({p}) + {n}))) ==> acc(loc(block_of({p}), k).v_int{a})',
            f'requires forall k: Int :: {{ loc(block_of({p}), k) }} ((offset_of({p}) <= k) && (k < (offset_of({p}) + {n}))) ==> acc(loc(block_of({p}), k).d_int{a})']

def wr(q, v):
    return [f'assert {q} != null', lt_row(q),
            f'assert !((perm(loc(block_of({q}), offset_of({q})).v_int) != write) || (perm(loc(block_of({q}), offset_of({q})).d_int) != write))',
            f'loc(block_of({q}), offset_of({q})).v_int := {v}', f'loc(block_of({q}), offset_of({q})).d_int := true']
def rd(q, v):
    return [f'assert {q} != null', lt_row(q),
            f'assert perm(loc(block_of({q}), offset_of({q})).v_int) > none',
            f'assert loc(block_of({q}), offset_of({q})).d_int',
            f'{v} := loc(block_of({q}), offset_of({q})).v_int']

for variant, cpp in (('c', False), ('cpp', True)):
    tag = 'C' if not cpp else 'C++ (null + 0 is null: the conditional value)'
    # b2: straight-line writes and reads through p + k
    body = rng_requires('p', 4, None)
    body += add_rows('q1', 'p', '1', cpp=cpp) + wr('q1', '11') + add_rows('q2', 'q1', '1', cpp=cpp) + wr('q2', '22') \
         + add_rows('q3', 'p', '3', cpp=cpp) + wr('q3', '33') + add_rows('r', 'q3', '2', sub=True, cpp=cpp) + rd('r', 'x') \
         + add_rows('s', 'p', '0', cpp=cpp) + wr('s', '0') + add_rows('u', 'q2', '1', cpp=cpp) + rd('u', 'y') \
         + ['assert x == 11 && y == 33', 'assert r == q1 && u == q3']
    writeb(f'b2_writes_{variant}', 'verified', [f'S51 (b) program 2 ({tag}): five p + k and one q - 2 over a parameter that owns four ints; writes and reads through the results.'],
           'p: Ref', ptrs('q1', 'q2', 'q3', 'r', 's', 'u') + ['x: Int', 'y: Int'], body)
    # b3: parameters p, q in one block, arithmetic and comparisons
    body = ['requires p != null && q != null && block_of(p) == block_of(q) && offset_of(p) + 3 <= offset_of(q) && offset_of(q) <= len(block_of(q)) && len(block_of(q)) <= 1000000',
            'requires (p == loc(block_of(p), offset_of(p))) && 0 <= offset_of(p)',
            'requires (q == loc(block_of(q), offset_of(q))) && 0 <= offset_of(q)',
            'requires acc(lvloc(block_of(p)).lv, wildcard)']
    body += add_rows('r', 'p', '1', cpp=cpp) + add_rows('s', 'q', '1', sub=True, cpp=cpp) + add_rows('u', 'r', '1', cpp=cpp) \
         + diff_rows('s', 'r', 'd') + order_rows('r', 's') + ['x := offset_of(r) <= offset_of(s)'] + order_rows('u', 's') + ['y := offset_of(u) <= offset_of(s)'] \
         + diff_rows('q', 'p', 'e') + ['assert d >= 1 && e >= 3 && x && y']
    writeb(f'b3_walk_{variant}', 'verified', [f'S51 (b) program 3 ({tag}): p, q in one block with p + 3 <= q; r = p + 1, s = q - 1, u = r + 1, their difference and ordering rows.'],
           'p: Ref, q: Ref', ptrs('r', 's', 'u') + ['d: Int', 'e: Int', 'x: Bool', 'y: Bool'], body)

# b1: range_loop_search with q = p + i in the loop body
src = open('kept/range_loop_search.vpr').read()
head, rest = src.split('// C/C++ function `search`')
old_rows = """    assert v_p__0 != null
    assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)
    assert !(((offset_of(v_p__0) + v_i__3) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + v_i__3)))
    assert perm(loc(block_of(v_p__0), offset_of(v_p__0) + v_i__3).v_int) > none
    assert loc(block_of(v_p__0), offset_of(v_p__0) + v_i__3).d_int
    if (((loc(block_of(v_p__0), offset_of(v_p__0) + v_i__3).v_int == v_x__2) ? 1 : 0) != 0) {"""
assert old_rows in rest
for variant, cpp in (('c', False), ('cpp', True)):
    L = add_rows('t__0', 'v_p__0', 'v_i__3', cpp=cpp)
    L += ['assert t__0 != null', lt_row('t__0'), 'assert perm(t__0.v_int) > none', 'assert t__0.d_int']
    new_rows = '\n'.join('    ' + l for l in L) + '\n    if (((t__0.v_int == v_x__2) ? 1 : 0) != 0) {'
    r2 = rest.replace(old_rows, new_rows).replace('  var kl_p_p__0__0: Perm', '  var kl_p_p__0__0: Perm\n  var t__0: Ref')
    tagt = 'C' if not cpp else 'C++ conditional value'
    hdr = f'// expect: verified\n// S51 (b) program 1 ({tagt}): range_loop_search\'s kept Viper with the read p[i] replaced by q = p + i; *q (the rows of item 2 for the value, then the rows of a plain *q).\n// (hand-written spike fixture of record 0065 (draft), not emitted by the tool and not checked by lint_viper.py; no inhale or assume)\n'
    open(f'{OUT}/s51_b1_loop_{variant}.vpr', 'w').write(hdr + head.split('\n', 1)[1] + '// C/C++ function `search`' + r2)

# correctness of the conditional value
write('b_null_plus_zero', 'verified',
      ['S51 (b) (C++): null + 0 is null: the conditional value; the row "p == null ==> 0 == 0" holds; the result equals null, and p + 0 of a non-null p is p.'],
      'p: Ref', ptrs('q', 'r') + [],
      ['requires p == null', 'requires (p == null) || ((p == loc(block_of(p), offset_of(p))) && 0 <= offset_of(p) && offset_of(p) <= len(block_of(p)))'] + add_rows('q', 'p', '0', cpp=True) + ['assert q == null'])
write('b_null_plus_one_fail', ERR,
      ['S51 (b) twin (C++): p + 1 with p possibly null: the row "p == null ==> 1 == 0" fails.'],
      'p: Ref', ptrs('q'),
      ['requires (p == null) || ((p == loc(block_of(p), offset_of(p))) && 0 <= offset_of(p) && offset_of(p) <= len(block_of(p)))', 'requires (p != null) ==> acc(lvloc(block_of(p)).lv, wildcard)', 'requires (p != null) ==> offset_of(p) + 1 <= len(block_of(p))'] + add_rows('q', 'p', '1', cpp=True, tag='null'))
write('b_nonnull_plus_one', 'verified',
      ['S51 (b) (C++): p + 1 with p a non-null pointer inside its object (offset + 1 <= len): the three rows hold and the value is loc(block_of(p), offset_of(p) + 1).'],
      'p: Ref', ptrs('q'),
      ['requires p != null && (p == loc(block_of(p), offset_of(p))) && 0 <= offset_of(p) && offset_of(p) < len(block_of(p))', 'requires acc(lvloc(block_of(p)).lv, wildcard)'] + add_rows('q', 'p', '1', cpp=True) + ['assert q == loc(block_of(p), offset_of(p) + 1)'])
