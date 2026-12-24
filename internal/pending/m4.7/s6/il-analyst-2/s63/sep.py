# sep.py: an impossible state (a node of the list is the block of the cell itself) built by hand, against the B2 loop's
# entry rows with and without the separation row; appended to base.vpr.  Usage: sep.py <base.vpr> <out-dir>
import sys, re
src = open(__file__.replace('sep.py', 'gen.py')).read()
exec(src[:src.index('# leak twins inside the body')])
NV = 'p_n__0.v_ptr_struct_0_node'
def shape(v):
    return f'  assume (({v} == null) || ((({v} == loc(block_of({v}), offset_of({v}))) && (0 <= offset_of({v}))) && (offset_of({v}) <= len(block_of({v}))))) && ((({v} != null) && (offset_of({v}) < len(block_of({v})))) ==> ((len(member({v}, 0)) == 1) && (len(member({v}, 1)) == 1)))'
def meth(name, sep, live_amt):
    m = [f'method {name}(p_n__0: Ref, h: Ref, amt_0: Perm)', '{', '  assume (none < amt_0) && (amt_0 < write)',
         '  assume p_n__0 != null && h != null', '  assume lvloc(block_of(h)) == lvloc(block_of(p_n__0))', shape('p_n__0'), shape('h'),
         f'  inhale acc(p_n__0.v_ptr_struct_0_node) && acc(p_n__0.d_ptr_struct_0_node) && p_n__0.d_ptr_struct_0_node && acc(lvloc(block_of(p_n__0)).lv, {live_amt}) && acc({P}(h), write)',
         f'  assume {NV} == h']
    rows = inst_entry(NV, 'p_n__0')
    m += rows if sep else rows[1:]
    if not sep:
        # what the loop's invariant takes: the cell's liveness (the atom's share) beside the instance's unit
        m.append(f'  exhale acc(lvloc(block_of(p_n__0)).lv, {live_amt}) && (acc({P}({NV}), write) && (({NV} != null) ==> acc(lvloc(block_of({NV})).lv, write)))')
    m += ['}', '']
    return m
ms = []
for name, sep, amt in (('sep_w', True, 'write'), ('nosep_w', False, 'write'), ('sep_amt', True, 'amt_0'), ('nosep_amt', False, 'amt_0')):
    ms += meth(name, sep, amt)
cut = next(i for i, l in enumerate(L) if l.startswith('method f_one_push__'))
endm = next(i for i, l in enumerate(L) if l.startswith('method ' + MALLOC))
open(out + '/sep.vpr', 'w').write('\n'.join(L[:cut] + ms + L[endm:]))
