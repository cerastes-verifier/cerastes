# gen2.py (S63): B2 (fill over *n) and the returns inside a loop (S12's landings) for B1 and B2.  Reuses gen.py's readers.
# Usage: gen2.py <base.vpr> <out-dir>
import sys, re
src = open(__file__.rsplit("/", 1)[0] + "/gen.py").read()
exec(src[:src.index('# leak twins inside the body')])

fo = method('fill_one')
lp = method('loop_place')
PN = 'p_n__0'
NV = 'v_n__0.v_ptr_struct_0_node'

sig_req = [l for l in fo if l.startswith('  requires')]
sig_ens = [l for l in fo if l.startswith('  ensures')]
assert len(sig_req) == 4 and len(sig_ens) == 1, (len(sig_req), len(sig_ens))

fw = find(lp, lambda l: l.strip().startswith('v_n__0 := p_n__0'))
w2 = find(lp, lambda l: l.strip().startswith('while'))
br = find(lp, lambda l: l.strip() == '{', w2)
ew = find(lp, lambda l: l == '  }', br)
# declarations of loop_place
LPVARS = [l for l in lp[:fw] if l.startswith('  var ')]
PRE = lp[fw + 2:w2]          # after `v_k__1 := p_k__1`
INVS = lp[w2 + 1:br - 1]
DECR2 = lp[br - 1]
# body: the triggers, then set_null's rows; then ++i and the back-edge rows
body = lp[br + 1:ew]
trig = [l for l in body if l.strip().startswith('if (')]
inc = find(body, lambda l: l.strip().startswith('assert !(((v_i__2 + 1)'))
BACK = body[inc:]
call = find(lp, lambda l: l.strip().startswith('f_set_null'), br)
# fill_one: the call rows of push(n, v) and the rows of the postcondition
ca = find(fo, lambda l: l.strip() == 'assert v_n__0 != null')
cb = find(fo, lambda l: l.strip().startswith(PUSH + '('), ca)
PUSHN = [l.replace('v_v__1', 'v_i__2') for l in fo[ca:cb + 1]]
tl = find(fo, lambda l: l.strip() == 'label l_end')
TAIL = fo[cb + 1:tl]         # the ensures' rows, `exm_P1__0 := ...` among them
LEAKTAIL = fo[tl:]
TAIL_N = [re.sub(r'\+ 1\)$', '+ v_k__1)', l) for l in TAIL]
assert any('+ v_k__1)' in l for l in TAIL_N)
AFTER = lp[ew + 1:find(lp, lambda l: l.strip() == 'assert p_n__0 != null', ew)]

def unit(cv):
    return unit_inv(cv)

def store(val):
    return ['    assert v_n__0 != null', f'    assert !((perm({NV}) != write) || (perm(v_n__0.d_ptr_struct_0_node) != write))',
            f'    {NV} := {val}', '    v_n__0.d_ptr_struct_0_node := true']

def read_n(tmp):
    return ['    assert v_n__0 != null', f'    assert perm({NV}) > none', '    assert v_n__0.d_ptr_struct_0_node',
            f'    {tmp} := {NV}', f'    assert ({tmp} != null) ==> (perm(lvloc(block_of({tmp})).lv) > none)']

def dispose(tmp):
    return [f'    assert perm({P}({tmp})) >= write', f'    assert ({tmp} != null) ==> (perm(lvloc(block_of({tmp})).lv) == write)',
            f'    {DISP}({tmp})']

def b2(name, body_extra=(), ens_count='v_k__1', probes=False, early=None, ens_op='==', sep=True):
    assert 'p_v__1' in sig_req[0]
    reqs = [sig_req[1], sig_req[2], sig_req[3].replace('< 2147483647', '< 1000'),
            '  requires ((-2147483648) <= p_k__1) && (p_k__1 <= 2147483647)', '  requires (0 <= p_k__1) && (p_k__1 < 1000)']
    ens = sig_ens[0].replace(' == (old(', f' {ens_op} (old(').replace('+ 1))', f'+ p_k__1))')
    reqs = [r for r in reqs]
    m = [f'method {name}(p_n__0: Ref, p_k__1: Int, amt_0: Perm, p_q__3: Ref)'] + reqs + [ens, '{']
    m += LPVARS + ['  var t__1: Ref', '  var t__2: Ref', '  var t__5: Ref', '  var exm_P1__0: Ref']
    m += ['  v_n__0 := p_n__0', '  v_k__1 := p_k__1'] + PRE
    if sep:
        m += inst_entry(NV, 'v_n__0')
    else:
        m += inst_entry(NV, 'v_n__0')[1:]
    m.append(lp[w2])
    for l in INVS:
        if l.strip().startswith('invariant (true && '):
            break
        m.append(l)
    m.append(unit(NV))
    m.append(f'    invariant ({get(NV)} == old({get("p_n__0.v_ptr_struct_0_node")}) + v_i__2) && (0 <= v_i__2) && (v_i__2 <= v_k__1)')
    m.append(DECR2)
    m.append('  {')
    if probes:
        m += probe('    ')
    m += trig
    if early is not None:
        m += ['    if (v_i__2 == 3) {'] + ['  ' + x for x in early] + ['      goto l_ret__1', '    }']
    m += PUSHN
    if probes:
        m += probe('    ')
    m += list(body_extra)
    m += BACK
    if sep:
        m += inst_back(NV, 'v_n__0')
    else:
        m += inst_back(NV, 'v_n__0')[1:]
    m.append('  }')
    if probes:
        m += probe()
    m += AFTER
    tail = [re.sub(r'\+ v_k__1\)$', f'+ {ens_count})', l).replace(' == (old(', f' {ens_op} (old(') for l in TAIL_N]
    m += tail
    if early is not None:
        m += ['  goto l_end', '  label l_ret__1'] + tail + ['  goto l_end']
    m += LEAKTAIL[:-1] + ['}', '']
    return m

# ---- B1 with a `return` inside the loop (a list handed back, or lost)
rc = method('ret_cell')
ri = find(rc, lambda l: l.strip().startswith('res := t__1'))
rx = find(rc, lambda l: l.strip().startswith('exhale'), ri)
rg = find(rc, lambda l: l.strip() == 'goto l_end', rx)
RET_CELLEND = rc[ri + 1:rx + 1]
RET_ROWS = rc[rx + 1:rg]
READRES = [l for l in rc[find(rc, lambda l: l.strip().startswith('f_push')) + 1:ri + 1]]

def b1ret(name, early='handback', ens='<=', void=False, probes=False):
    rows = list(RET_ROWS)
    if ens is not None:
        rows += [f'  assert perm({P}(res)) > none',
                 f'  assert {get("res")} {ens} v_k__0']
    m = [f'method {name}(p_k__0: Int)' + ('' if void else ' returns (res: Ref)'),
         '  requires ((-2147483648) <= p_k__0) && (p_k__0 <= 2147483647)',
         '  requires (0 <= p_k__0) && (p_k__0 < 1000)', '{',
         '  var v_k__0: Int', '  var v_head__0: Ref', '  var v_head__1: Ref', '  var v_first__2: Ref',
         '  var v_i__2: Int', '  var t__0: Ref', '  var t__1: Ref'] + CELLDECL + ['  v_k__0 := p_k__0']
    m += ALLOC + FOLDNULL + ['  v_i__2 := 0'] + cell(CELLSNAP) + inst_entry(CV, 'v_head__0')
    m.append('  while (v_i__2 < v_k__0)')
    m.append('    invariant ((-2147483648) <= v_i__2) && (v_i__2 <= 2147483647)')
    m += cell(CELLINV)
    m.append(unit_inv(CV))
    m.append(f'    invariant ({get(CV)} == v_i__2) && (0 <= v_i__2) && (v_i__2 <= v_k__0)')
    m.append('    decreases v_k__0 - v_i__2')
    m.append('  {')
    if probes:
        m += probe('    ')
    ret_read = [l.replace('res := t__1', 'res := t__1') for l in READRES]
    if early == 'handback':
        e = ind(ret_read)
    elif early == 'leak':
        e = [f'    fold acc({P}(null), write)', '    res := null'] if not void else []
    elif early == 'dispose':
        e = ind(DREF)
    else:
        e = []
    m += ['    if (v_i__2 == 3) {'] + ind(e) + ['      goto l_ret__1', '    }']
    m += ind([l.replace(f'{PUSH}(v_head__0, 1,', f'{PUSH}(v_head__0, v_i__2,') for l in PUSHCALL])
    m.append('    v_i__2 := v_i__2 + 1')
    m.append(cell([CELLBACK])[0])
    m += inst_back(CV, 'v_head__0')
    m.append('  }')
    if probes:
        m += probe()
    if void:
        m += DREF + CELLEND + ['  goto l_end', '  label l_ret__1'] + CELLEND + ['  goto l_end']
    else:
        m += ret_read + RET_CELLEND + rows + ['  goto l_end', '  label l_ret__1'] + RET_CELLEND + rows + ['  goto l_end']
    m.append('  label l_end')
    m.append('  assert forperm t: Ref [t.tok] :: false')
    if void:
        m.append(f'  assert forperm x: Ref [{P}(x)] :: false')
    else:
        m += [f'  assert perm({P}(res)) <= write', f'  assert forperm x: Ref [{P}(x)] :: x == res']
    m += ['}', '']
    return m

def write2(fname, methods):
    cut = next(i for i, l in enumerate(L) if l.startswith('method f_one_push__'))
    endm = next(i for i, l in enumerate(L) if l.startswith('method ' + MALLOC))
    txt = L[:cut] + [x for m in methods for x in m] + L[endm:]
    open(out + '/' + fname, 'w').write('\n'.join(txt))

drop_list2 = ['    fold acc(%s(null), write)' % P, f'    t__2 := {PUSHV}(null, v_i__2)']
dangle = read_n('t__5') + dispose('t__5')
disp_ref_n = [l.replace('v_head__0', 'v_n__0') for l in DREF]
write2('b2_pos.vpr', [b2('b2_pos', probes=True), b2('b2_ret_pos', early=[], ens_op='<=', probes=True),
                      b1ret('b1ret_handback', probes=True), b1ret('b1ret_dispose', early='dispose', void=True, probes=True)])
write2('b2_twins.vpr', [
    b2('t2_dangling', body_extra=dangle),
    b2('t2_dispose_ref', body_extra=disp_ref_n),
    b2('t2_assign_n', body_extra=['    v_n__0 := p_q__3']),
    b2('t2_store_unowned', body_extra=store('p_q__3')),
    b2('t2_leak_list', body_extra=drop_list2),
    b2('t2_count_post', ens_count='v_k__1 + 1'),
    b2('t2_ret_dangling', early=dangle, ens_op='<='),
    b1ret('t1_ret_leak', early='leak'),
    b1ret('t1_ret_count', ens='=='),
    b1ret('t1_ret_leak_void', early='none', void=True),
])
