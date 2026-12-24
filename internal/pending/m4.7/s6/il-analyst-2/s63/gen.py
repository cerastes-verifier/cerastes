# gen.py (S63): composes the B1, B2 and (c) methods from cerastes's own emission (base.vpr: one_push, loop_val, loop_cell,
# loop_place, fill_one) and appends them to it.  Every row is a line of that emission with names substituted, except the
# ones marked NEW below.  Usage: gen.py <base.vpr> <out-dir>
import re, sys
base, out = sys.argv[1], sys.argv[2]
L = open(base).read().split('\n')

def method(name):
    for i, l in enumerate(L):
        if re.match(r'method f_%s__\d+\(' % name, l):
            j = i
            while L[j] != '}':
                j += 1
            return L[i:j + 1]
    raise SystemExit('no method ' + name)

def find(m, pred, start=0):
    for i in range(start, len(m)):
        if pred(m[i]):
            return i
    raise SystemExit('not found')

def mid(name):
    return re.match(r'method (\w+)', method(name)[0]).group(1)

PUSH, PUSHV, DISPR, DISP = mid('push'), mid('push_val'), mid('dispose_ref'), mid('nodes_dispose')
MALLOC = next(re.match(r'method (\w+)', l).group(1) for l in L if l.startswith('method f_malloc__'))
P = next(re.search(r'(P_nodes__\d+)', l).group(1) for l in L if 'P_nodes__' in l)
PG = next(re.search(r'(pg_nodes_count__\d+)', l).group(1) for l in L if 'pg_nodes_count__' in l)
CV = 'v_head__0.v_ptr_struct_0_node'
CL = 'lvloc(block_of(v_head__0)).lv'

op = method('one_push')
a0 = find(op, lambda l: 'alloc_ptr_struct_0_node()' in l)
ALLOC = op[a0:a0 + 4]
f0 = a0 + 4
f1 = find(op, lambda l: l.strip().startswith('fold acc(' + P), f0)
FOLDNULL = op[f0:f1 + 1]
p1 = find(op, lambda l: l.strip().startswith(PUSH + '('), f1)
PUSHCALL = op[f1 + 1:p1 + 1]
r1 = find(op, lambda l: l.strip().startswith('v_first__2 :='), p1)
READ = op[p1 + 1:r1 + 1]
c1 = find(op, lambda l: 'pg_nodes_count' in l and '== 1' in l, r1)
CHECK = op[r1 + 1:c1 + 1]
d1 = find(op, lambda l: l.strip().startswith(DISPR + '('), c1)
DREF = op[c1 + 1:d1 + 1]
e1 = find(op, lambda l: l.strip().startswith('exhale'), d1)
CELLEND = op[d1 + 1:e1 + 1]

lv = method('loop_val')
w = find(lv, lambda l: l.strip().startswith('while'))
brace = find(lv, lambda l: l.strip() == '{', w)
endw = find(lv, lambda l: l == '  }', brace)
WHILE, INV, DECR = lv[w], lv[w + 1:brace - 1], lv[brace - 1]
assert DECR.strip().startswith('decreases')

lc = method('loop_cell')
k0 = find(lc, lambda l: l.strip().startswith('kl_v_p__1__0 :='))
kw = find(lc, lambda l: l.strip().startswith('while'))
CELLSNAP = lc[k0:kw]
kb = find(lc, lambda l: l.strip() == '{', kw)
CELLINV = [l for l in lc[kw + 1:kb] if 'v_p__1' in l]
kend = find(lc, lambda l: l == '  }', kb)
CELLBACK = lc[kend - 1]
assert 'kv_v_p__1__0' in CELLBACK

def cell(lines):
    return [l.replace('v_p__1__0', 'v_head__0__0').replace('v_p__1', 'v_head__0') for l in lines]

CELLDECL = ['  var kl_v_head__0__0: Perm', '  var kv_v_head__0__0: Perm', '  var kd_v_head__0__0: Perm',
            '  var vs_v_head__0__0: Ref', '  var ds_v_head__0__0: Bool']

def ind(lines, extra='  '):
    return [extra + l for l in lines]

# ---- the instance rows over the value of a cell (NEW: the rows of record 0070 item 11 with the cell's text as `a`,
# and record 0076 item 16's separation row)
def inst_entry(cv, cellref, pad='  '):
    return [pad + f'assert ({cv} != null) ==> (lvloc(block_of({cv})) != lvloc(block_of({cellref})))',
            pad + f'assert perm({P}({cv})) >= write',
            pad + f'assert ({cv} != null) ==> (perm(lvloc(block_of({cv})).lv) == write)',
            pad + f'assert perm({P}({cv})) > none']

def inst_back(cv, cellref, pad='    '):
    return inst_entry(cv, cellref, pad) + [
        pad + 'assert forperm t: Ref [t.tok] :: false',
        pad + f'assert perm({P}({cv})) <= write',
        pad + f'assert forperm x: Ref [{P}(x)] :: x == {cv}']

def unit_inv(cv):
    return f'    invariant acc({P}({cv}), write) && (({cv} != null) ==> acc(lvloc(block_of({cv})).lv, write))'

def get(x):
    return f'(({x} == {x}) ? {PG}({x}) : 0)'

LEAKEND = ['  label l_end', '  assert forperm t: Ref [t.tok] :: false', f'  assert forperm x: Ref [{P}(x)] :: false']

probe_n = 0
def probe(pad='  '):
    global probe_n
    probe_n += 1
    return [f'{pad}var nd{probe_n}: Bool // probe {probe_n}', f'{pad}if (nd{probe_n}) {{ assert false }}']

# ---- B1: build(k)
def b1(name, inv=True, count='v_i__2', body_extra=(), body_after_push=True, postcount='v_k__0', probes=False, drop_i=False,
       keep_count=True, check=True, stale=False):
    m = [f'method {name}(p_k__0: Int)',
         '  requires ((-2147483648) <= p_k__0) && (p_k__0 <= 2147483647)',
         '  requires (0 <= p_k__0) && (p_k__0 < 1000)',
         '{', '  var v_k__0: Int', '  var v_head__0: Ref', '  var v_head__1: Ref', '  var v_first__2: Ref',
         '  var v_i__2: Int', '  var t__0: Ref', '  var t__1: Ref', '  var t__2: Ref', '  var t__4: Ref', '  var v_old__4: Ref'] + CELLDECL + ['  v_k__0 := p_k__0']
    m += ALLOC + FOLDNULL + ['  v_i__2 := 0'] + cell(CELLSNAP)
    if inv:
        m += inst_entry(CV, 'v_head__0')
    m.append('  while (v_i__2 < v_k__0)')
    m.append('    invariant ((-2147483648) <= v_i__2) && (v_i__2 <= 2147483647)')
    m += cell(CELLINV)
    pure = '(0 <= v_i__2) && (v_i__2 <= v_k__0)'
    if inv:
        m.append(unit_inv(CV))
        if keep_count:
            pure = f'({get(CV)} == {count}) && ' + pure
        else:
            pure = f'({get(CV)} <= v_i__2) && ' + pure
    m.append(f'    invariant {pure}')
    m.append('    decreases v_k__0 - v_i__2')
    m.append('  {')
    if probes:
        m += probe('    ')
    push = [l.replace(f'{PUSH}(v_head__0, 1,', f'{PUSH}(v_head__0, v_i__2,') for l in PUSHCALL]
    if stale:
        m += ind([l.replace('v_first__2', 'v_old__4').replace('t__1', 't__4') for l in READ])
    m += ind(push)
    if stale:
        x = 'v_old__4'
        m += [f'    assert perm({P}({x})) >= write', f'    assert ({x} != null) ==> (perm(lvloc(block_of({x})).lv) == write)',
              f'    {DISP}({x})']
    if probes:
        m += probe('    ')
    m += list(body_extra)
    m.append('    v_i__2 := v_i__2 + 1')
    m.append(cell([CELLBACK])[0])
    if inv:
        m += inst_back(CV, 'v_head__0')
    m.append('  }')
    if probes:
        m += probe()
    if inv and check:
        m += READ + [l.replace('== 1)', f'== {postcount})') for l in CHECK]
    m += DREF + CELLEND
    if probes:
        m += probe()
    m += LEAKEND + ['}', '']
    return m

# ---- (c): a predicate loop over another list beside the local; the local's cell and instance stay in the frame
def c_loop(name, probes=False, dispose_head=True, body_push_head=False):
    m = [f'method {name}(p_k__0: Int)',
         '  requires ((-2147483648) <= p_k__0) && (p_k__0 <= 2147483647)',
         '  requires (0 <= p_k__0) && (p_k__0 < 1000)',
         '{', '  var v_k__0: Int', '  var v_head__0: Ref', '  var v_head__1: Ref', '  var v_first__2: Ref',
         '  var v_i__2: Int', '  var t__0: Ref', '  var t__1: Ref', '  var v_other__3: Ref', '  var t__3: Ref',
         '  v_k__0 := p_k__0']
    m += ALLOC + FOLDNULL + [l.replace(f'{PUSH}(v_head__0, 1,', f'{PUSH}(v_head__0, 7,') for l in PUSHCALL]
    # the other list: loop_val's own lines
    k0 = find(lv, lambda l: l.strip() == 'v_head__1 := null')
    pre = [l.replace('v_head__1', 'v_other__3') for l in lv[k0:w]]
    m += pre
    if body_push_head:
        m[m.index('  var t__3: Ref'):m.index('  var t__3: Ref')] = CELLDECL
        m += cell(CELLSNAP)
    m.append(WHILE)
    if body_push_head:
        m += cell(CELLINV)
    m += [l.replace('v_head__1', 'v_other__3') for l in INV]
    m.append(DECR)
    b = [l.replace('v_head__1', 'v_other__3') for l in lv[brace:endw + 1]]
    if probes:
        b = [b[0]] + probe('    ') + b[1:]
    if body_push_head:
        b = [b[0]] + ind([l.replace(f'{PUSH}(v_head__0, 1,', f'{PUSH}(v_head__0, v_i__2,') for l in PUSHCALL]) + b[1:-1] + \
            ['    ' + cell([CELLBACK])[0].strip(), b[-1]]
    m += b
    if probes:
        m += probe()
    disp = find(lv, lambda l: l.strip().startswith(DISP + '('), endw)
    m += [l.replace('v_head__1', 'v_other__3') for l in lv[endw + 1:disp + 1]]
    if dispose_head:
        m += READ + CHECK + DREF
    m += CELLEND
    if probes:
        m += probe()
    m += LEAKEND + ['}', '']
    return m

def write(fname, methods):
    cut = next(i for i, l in enumerate(L) if l.startswith('method f_one_push__'))
    endm = next(i for i, l in enumerate(L) if l.startswith('method ' + MALLOC))
    txt = L[:cut] + [x for m in methods for x in m] + L[endm:]
    open(out + '/' + fname, 'w').write('\n'.join(txt))

# leak twins inside the body (C: `struct node *x = push_val(NULL, i);` / `malloc(...)` dropped)
drop_list = ['    fold acc(%s(null), write)' % P, f'    t__2 := {PUSHV}(null, v_i__2)']
drop_token = [f'    t__2 := {MALLOC}()']
# `head = NULL;` with and without `fold nodes(NULL)`
null_store = [f'    v_head__0.v_ptr_struct_0_node := null']
fold_null = [f'    fold acc({P}(null), write)']
push_again = ind([l.replace(f'{PUSH}(v_head__0, 1,', f'{PUSH}(v_head__0, v_i__2,') for l in PUSHCALL])

write('b1_pos.vpr', [b1('b1_pos', probes=True), c_loop('c_pos', probes=True)])
write('b1_twins.vpr', [
    b1('t_noinst', inv=False),
    b1('t_leak_list', body_extra=drop_list),
    b1('t_leak_token', body_extra=drop_token),
    b1('t_count_entry', count='v_i__2 + 1'),
    b1('t_count_back', body_extra=push_again),
    b1('t_count_post', postcount='v_k__0 + 1'),
    b1('t_null_dropped', keep_count=False, body_extra=null_store + fold_null, check=False),
    b1('t_null_nofold', keep_count=False, body_extra=null_store, check=False),
    b1('t_stale', stale=True),
    c_loop('t_c_push_head_unnamed', body_push_head=True),
    c_loop('t_c_no_dispose', dispose_head=False),
])
