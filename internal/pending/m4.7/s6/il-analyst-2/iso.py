# iso.py: hand-made states appended to fix/weak.vpr (only the callee text of the spike's run is used): the caller's rows of
# `keep(a, b)` written out as cerastes writes them, over a state inhaled by hand, with and without the pair row
D = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/il-analyst-2'
w = open(D + '/fix/weak.vpr').read().split('\n')
# keep the preamble and the contracts; drop bodies of the caller methods (they have their own expected errors)
head = '\n'.join(w)
cut = head.index('method f_c_both_null__16()')
pre = head[:cut]
tail = head[head.index('method f_malloc__25()'):]
def shape(v):
    return f'  assume (({v} == null) || ((({v} == loc(block_of({v}), offset_of({v}))) && (0 <= offset_of({v}))) && (offset_of({v}) <= len(block_of({v}))))) && ((({v} != null) && (offset_of({v}) < len(block_of({v})))) ==> ((len(member({v}, 0)) == 1) && (len(member({v}, 1)) == 1)))'

def rows(a, b, pair=True):
    r = [shape(a), shape(b), f'  assert perm(P_nodes__1({a})) >= write',
         f'  assert ({a} != null) ==> (perm(lvloc(block_of({a})).lv) == write)',
         f'  assert perm(P_marks__3({b})) >= write',
         f'  assert ({b} != null) ==> (perm(lvloc(block_of({b})).lv) == write)']
    if pair:
        r.append(f'  assert ({a} != {b}) || ({a} == null)')
    r.append(f'  f_keep__10({a}, {b})')
    return '\n'.join(r)
def unit(p, a):
    return f'(acc(P_{p}({a}), write) && (({a} != null) ==> acc(lvloc(block_of({a})).lv, write)))'
def method(name, body, args='x: Ref'):
    return f'method {name}({args})\n{{\n{body}\n}}\n'
m = []
# one liveness cell held for two instances over one non-null pointer (not a state of cerastes): the pair row fails
one_cell = ('  assume x != null\n  inhale acc(P_nodes__1(x), write) && acc(P_marks__3(x), write) && acc(lvloc(block_of(x)).lv, write)\n')
m.append(method('iso_pair', one_cell + rows('x', 'x')))
m.append(method('iso_nopair', one_cell + rows('x', 'x', False)))
# the same state for x == null: the pair row passes and the call goes through
two_nulls = '  inhale ' + unit('nodes__1', 'null') + ' && ' + unit('marks__3', 'null') + '\n'
m.append(method('iso_null', two_nulls + rows('null', 'null') + '\n  var nd: Bool\n  if (nd) { assert false }', args=''))
m.append(method('iso_null_nopair', two_nulls + rows('null', 'null', False), args=''))
# both units as cerastes inhales them: Silicon derives that two non-null pointers are in different blocks
m.append(method('iso_blocks', '  inhale ' + unit('nodes__1', 'a') + ' && ' + unit('marks__3', 'b') +
                '\n  assert (a != null && b != null) ==> block_of(a) != block_of(b)\n  assert (a != null && b != null) ==> a != b\n'
                '  var nd: Bool\n  if (nd) { assert false }', args='a: Ref, b: Ref'))
# one block, two different pointers, both units: infeasible, so `assert false` passes (never a state a caller can give)
m.append(method('iso_sameblock_units', '  assume a != null && b != null && a != b && block_of(a) == block_of(b)\n  inhale ' +
                unit('nodes__1', 'a') + ' && ' + unit('marks__3', 'b') + '\n  assert false', args='a: Ref, b: Ref'))
# one block, two different pointers, ONE liveness cell (not a state of cerastes): every row passes, Silicon's exhale fails
m.append(method('iso_sameblock_onecell', '  assume a != null && b != null && a != b && block_of(a) == block_of(b)\n'
                '  inhale acc(P_nodes__1(a), write) && acc(P_marks__3(b), write) && acc(lvloc(block_of(a)).lv, write)\n' + rows('a', 'b'),
                args='a: Ref, b: Ref'))
# the callee side at two nulls: its requires with a == b == null is a feasible state
m.append(method('iso_callee_nulls', '  assume a == null && b == null\n  inhale ' + unit('nodes__1', 'a') + ' && ' + unit('marks__3', 'b') +
                '\n  var nd: Bool\n  if (nd) { assert false }', args='a: Ref, b: Ref'))
open(D + '/fix/iso.vpr', 'w').write(pre + '\n'.join(m) + '\n' + tail)
