exec(open('gen_ab_head.py').read())
OUT = 'fx_cd3'
os.makedirs(OUT, exist_ok=True)
src = open('kept/range_loop_search.vpr').read()
head = src.split('// C/C++ function `search`')[0]
head = '\n'.join(head.split('\n')[2:])          # drop the "emitted" comment line
P = 'p_p__0'
def rng(var, perm_amt='amt_0'):
    return f'(offset_of({var}) <= k) && (k < (offset_of({var}) + p_n__1))'
RB = f'{{ loc(block_of({P}), k) }}'
def Q(body):
    return f'forall k: Int :: {RB} {body}'
R_IN = f'((offset_of({P}) <= k) && (k < (offset_of({P}) + p_n__1)))'
WFP = f'({P} == null) || ((({P} == loc(block_of({P}), offset_of({P}))) && (0 <= offset_of({P}))) && (offset_of({P}) <= len(block_of({P}))))'
def wf(x):
    return f'({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x}))))'
CONTRACT_REQ = f'''  requires ((-2147483648) <= p_n__1) && (p_n__1 <= 2147483647)
  requires ((-2147483648) <= p_x__2) && (p_x__2 <= 2147483647)
  requires (none < amt_0) && (amt_0 < write)
  requires {WFP}
  requires {P} != null
  requires 0 <= p_n__1
  requires (offset_of({P}) + p_n__1) <= len(block_of({P}))
  requires {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).v_int, amt_0)")}
  requires {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).d_int, amt_0)")}
  requires {Q(f"{R_IN} ==> loc(block_of({P}), k).d_int")}
  requires {Q(f"{R_IN} ==> (((-2147483648) <= loc(block_of({P}), k).v_int) && (loc(block_of({P}), k).v_int <= 2147483647))")}
  requires acc(lvloc(block_of({P})).lv, amt_0)
'''
CONTRACT_ENS = f'''  ensures ((-2147483648) <= res) && (res <= 2147483647)
  ensures {P} != null
  ensures 0 <= p_n__1
  ensures (offset_of({P}) + p_n__1) <= len(block_of({P}))
  ensures {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).v_int, amt_0)")}
  ensures {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).d_int, amt_0)")}
  ensures {Q(f"{R_IN} ==> loc(block_of({P}), k).d_int")}
  ensures acc(lvloc(block_of({P})).lv, amt_0)
  ensures (res == (-1)) || ((0 <= res) && (res < p_n__1) && (loc(block_of({P}), offset_of({P}) + res).v_int == p_x__2))
'''
def entry_rows():
    return [f'assert {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).v_int, amt_0)")}',
            f'assert {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).d_int, amt_0)")}']
def exit_rows_search(ret):
    return [f'res := {ret}',
            f'assert {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).v_int, amt_0)")}',
            f'assert {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).d_int, amt_0)")}',
            f'assert perm(lvloc(block_of({P})).lv) >= amt_0']
def loop_invs(extra, kept_vals=True):
    L = [f'invariant (({P} != null) ==> acc(lvloc(block_of({P})).lv, kl))',
         f'invariant {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).v_int, amt_0)")}',
         f'invariant {Q(f"{R_IN} ==> acc(loc(block_of({P}), k).d_int, amt_0)")}',
         f'invariant {Q(f"({R_IN} && old[lh_0](loc(block_of({P}), k).d_int)) ==> loc(block_of({P}), k).d_int")}',
         f'invariant {Q(f"({R_IN} && loc(block_of({P}), k).d_int) ==> (((-2147483648) <= loc(block_of({P}), k).v_int) && (loc(block_of({P}), k).v_int <= 2147483647))")}',
         f'invariant {Q(f"{R_IN} ==> (loc(block_of({P}), k).v_int == old[lh_0](loc(block_of({P}), k).v_int))")}']
    return L + extra
def order_stmt(x, y):   # item 7's meaning of x <= y: both non-null, one block, offsets ordered
    return f'(({x} != null) && ({y} != null) && (block_of({x}) == block_of({y})) && (offset_of({x}) <= offset_of({y})))'

def loop_method(name, expect, comment, *, walker='v_q__4', extra_inv, guard_le=False, wf_conj=True, stepped_param=False, strict_end=True, pre_extra='', vac=False):
    """a search loop that walks a pointer.  walker: the Viper local that is stepped.  guard: walker < p + n (or <= when guard_le)."""
    q = walker
    L = []
    L.append(f'method f_search__0({P}: Ref, p_n__1: Int, p_x__2: Int, amt_0: Perm) returns (res: Int)')
    L.append(CONTRACT_REQ.rstrip('\n'))
    L.append(CONTRACT_ENS.rstrip('\n'))
    L.append('  decreases')
    L.append('{')
    L.append('  var v_p__0: Ref\n  var v_n__1: Int\n  var v_x__2: Int\n  var kl: Perm\n  var t__0: Ref')
    if not stepped_param:
        L.append('  var v_q__4: Ref')
    L.append('  v_p__0 := p_p__0\n  v_n__1 := p_n__1\n  v_x__2 := p_x__2')
    if not stepped_param:
        L.append(f'  {lt_row("v_p__0")}')
        L.append('  v_q__4 := v_p__0')
    L.append(f'  kl := perm(lvloc(block_of({P})).lv)')
    for r in entry_rows():
        L.append('  ' + r)
    L.append('  label lh_0')
    invs = loop_invs(extra_inv)
    if wf_conj:
        invs.append(f'invariant {wf(q)}')
    L.append('  while (true)')
    for i in invs:
        L.append('    ' + i)
    L.append(f'    decreases (offset_of({P}) + p_n__1) - offset_of({q}) + 1')
    L.append('  {')
    # the guard: q < p + n   (rows: p + n then the ordering)
    B = []
    B += add_rows('t__0', 'v_p__0' if not stepped_param else P, 'v_n__1')
    # in the stepped-parameter case "p + n" is the formal's: use the entry value
    B += order_rows(q, 't__0')
    cmp_op = '<=' if guard_le else '<'
    B.append(f'if (!(offset_of({q}) {cmp_op} offset_of(t__0))) {{')
    B.append('  goto l_done')
    B.append('}')
    if vac:
        B.append('assert false  // ROW-PERM')
    # *q == x
    B += [f'assert {q} != null', lt_row(q), f'assert perm({q}.v_int) > none' + ('' if vac else '  // ROW-PERM'), f'assert {q}.d_int']
    B.append(f'if ({q}.v_int == v_x__2) {{')
    B.append(f'  {chr(10).join(["  " + l for l in exit_rows_search(f"offset_of({q}) - offset_of({P if stepped_param else 'v_p__0'})")]).strip()}')
    # the return: assert the contract (as emitted) -- facts for ensures
    B.append('  goto l_end')
    B.append('}')
    # q++ : p + 1 value rows then assign
    B += add_rows(q, q, '1')
    B.append(f'assert !(perm(lvloc(block_of({P})).lv) < kl)')
    B += entry_rows()
    L += ['    ' + b for b in B]
    L.append('  }')
    L.append('  label l_done')
    L += ['  ' + l for l in exit_rows_search('-1')]
    L.append('  goto l_end')
    L.append('  label l_end')
    L.append('}')
    text = '\n'.join(L)
    # the postcondition rows after return paths: assert ensures
    return text

def emit(name, expect, comment, **kw):
    body = loop_method(name, expect, comment, **kw)
    lines = ['// expect: ' + expect] + ['// ' + c for c in comment] + ['// (hand-written spike fixture of record 0065 (draft), not emitted by the tool and not checked by lint_viper.py; no `define`: every row is expanded as lowering will write it; no inhale or assume)']
    text = '\n'.join(lines) + '\n' + head + '\n' + body + '\n'
    text = text.replace('  // ROW-PERM', '  // ROW' if '@ROW' in expect else '')
    if '@ROW' in expect:
        ln = [i + 1 for i, l in enumerate(text.split('\n')) if l.endswith('// ROW')]
        assert len(ln) == 1, (name, ln)
        text = text.replace('@ROW', '@ L%d' % ln[0], 1)
    open(f'{OUT}/s51_{name}.vpr', 'w').write(text)

TP = f'loc(block_of({P}), offset_of({P}) + p_n__1)'
def stmt_walk(q, old=False):
    pp = f'old({P})' if old else P
    return f'invariant ((({pp} != null) && ({q} != null) && (block_of({pp}) == block_of({q})) && (offset_of({pp}) <= offset_of({q}))) && (({q} != null) && (block_of({q}) == block_of({pp})) && (offset_of({q}) <= (offset_of({pp}) + p_n__1))))'
def stmt_wf(q):
    return f'invariant ({q} == loc(block_of({q}), offset_of({q}))) && ({P} == loc(block_of({P}), offset_of({P})))'
ERRP = 'error assert:assertion.false @ROW'
emit('c_walk_wfconj', 'verified',
     ['S51 (c), item 13 (default): a walking pointer q over a parameter range: p <= q && q <= p + n in item 7\'s meaning (both non-null, one block, ordered) plus the automatic WF(q) conjunct; the guard q < p + n (rows: p + n, then the ordering); *q (null, lifetime, permission, flag); the step q++.',
      'int search(const int *p, int n, int x) requires reads_range(p, n): const int *q = p; while (q < p + n) { if (*q == x) return q - p; q++; } return -1;'],
     extra_inv=[stmt_walk('v_q__4')], wf_conj=True)
emit('c_walk_nowf_fail', ERRP,
     ['S51 (c) twin (what *q needs): the same loop WITHOUT the WF(q) conjunct and with item 7\'s meaning only (a statement of one block and the order, no q == loc(block_of(q), offset_of(q))): the permission row of *q fails (no chunk is known for q).'],
     extra_inv=[stmt_walk('v_q__4')], wf_conj=False)
emit('c_walk_cmpwf', 'verified',
     ['S51 (c), the table\'s alternative: no automatic WF conjunct, but item 7\'s meaning of an ordering gains q == loc(block_of(q), offset_of(q)) for both operands (so the user\'s invariant a <= q && q <= a + n carries it).'],
     extra_inv=[stmt_walk('v_q__4'), stmt_wf('v_q__4')], wf_conj=False)
emit('c_walk_leave_fail', ERRP,
     ['S51 (c) twin: the guard is q <= p + n: *q at q == p + n reads one past the range: the permission row fails (permission); the invariant, the step and the postcondition hold.'],
     extra_inv=[stmt_walk('v_q__4')], wf_conj=True, guard_le=True)
emit('c_walk_nolower_fail', ERRP,
     ['S51 (c) twin: the invariant keeps q <= p + n (the upper bound) but not p <= q: with the guard q < p + n alone the offset of q is not known to be at least the first slot of the range: the permission row of *q fails. (The upper bound itself is NOT needed for the read: the guard gives it; the variant that dropped only the upper bound verified.)'],
     extra_inv=[f'invariant ((v_q__4 != null) && (block_of(v_q__4) == block_of({P})) && (offset_of(v_q__4) <= (offset_of({P}) + p_n__1)))'], wf_conj=True)
# (d) the stepped parameter
emit('d_stepped_param', 'verified',
     ['S51 (d), items 12 and 13: the same loop over a STEPPED PARAMETER: the loop steps the body copy v_p of p (an assigned parameter); its range place stays the formal\'s; old(p) in the invariant is the formal (the entry value); the guard is p < old(p) + n.',
      'int search(const int *p, int n, int x) requires reads_range(p, n): while (p < old p + n) { if (*p == x) return p - old p; p++; } return -1;'],
     walker='v_p__0', stepped_param=True, extra_inv=[stmt_walk('v_p__0', old=True)], wf_conj=True)
emit('d_stepped_param_leave_fail', ERRP,
     ['S51 (d) twin: the guard p <= old(p) + n: *p at p == old(p) + n leaves the range: the permission row fails.'],
     walker='v_p__0', stepped_param=True, extra_inv=[stmt_walk('v_p__0', old=True)], wf_conj=True, guard_le=True)

emit('c_walk_vacuity_fail', ERRP,
     ['S51 (c) vacuity: the walking loop of c_walk_wfconj with assert false right after the guard (inside the loop): reported once, so the invariants, the guard rows and the WF conjunct are not contradictory.'],
     extra_inv=[stmt_walk('v_q__4')], wf_conj=True, vac=True)
