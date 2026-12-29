import re, sys
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6/hand-r')
from mk import *

C = (0,)
# row 1: a global array
g = 'GB_g__0()'
build('r1', 'r1', C)
build('r1_w_store', 'r1', C, edit=const_store('f_all__0', 'loc(GB_g__0(), 0)', '0'))
build('r1_w_mainstore', 'r1', C, edit=const_store('f_main__2', 'loc(GB_g__0(), 0)', '1'))
build('r1_w_retwrite', 'r1', C, skip_half=[('f_all__0', r'^  assert forall')])
build('r1_w_reqwrite', 'r1', C, skip_half=[('f_all__0', r'^  requires forall')])
build('r1_w_psWrite_mainstore', 'r1', C, skip_half=[('program_start', r'^  ensures')],
      edit=const_store('f_main__2', 'loc(GB_g__0(), 0)', '1'))
build('r1_vac', 'r1', C, edit=vac('f_all__0', 'f_see__1', 'f_main__2'))

# row 2: a member array of a structure local, under owns(*p)
FZ2 = [('f_main__1', 'v_s__0', 5, '  fz_carr(loc(member(v_s__0, 0), 0), 2)\n')]
build('r2', 'r2', C, FZ2)
build('r2_w_store_callee', 'r2', C, FZ2, edit=const_store('f_use__0', 'loc(member(p_s__0, 0), 0)', '1'))
build('r2_w_store_main', 'r2', C, FZ2, edit=const_store('f_main__1', 'loc(member(v_s__0, 0), 0)', '1'))
build('r2_w_short', 'r2', C, [('f_main__1', 'v_s__0', 5, '  fz_carr(loc(member(v_s__0, 0), 0), 1)\n')])
build('r2_w_nofreeze', 'r2', C, [('f_main__1', 'v_s__0', 5, '')])
build('r2_w_retwrite', 'r2', C, FZ2, skip_half=[('f_use__0', r'^  assert forall')])
build('r2_w_reqwrite', 'r2', C, FZ2, skip_half=[('f_use__0', r'^  requires forall')])
build('r2_vac', 'r2', C, FZ2, edit=vac('f_use__0', 'f_main__1'))

# row 3: owns_range and reads_range at a call, a return, in a loop; an element atom
FZ3 = [('f_main__4', 'v_a__0', 4, '  fz_carr(v_a__0, 2)\n')]
build('r3', 'r3', C, FZ3)
build('r3_w_store_range', 'r3', C, FZ3, edit=const_store('f_bump__0', 'v_p__0', 'offset_of(v_p__0) + 1'))
build('r3_w_store_elem', 'r3', C, FZ3, edit=const_store('f_one__3', 'v_p__0', 'offset_of(v_p__0) + 1'))
build('r3_w_ret_range', 'r3', C, FZ3, skip_half=[('f_bump__0', r'^  assert forall')])
build('r3_w_ret_elem', 'r3', C, FZ3, skip_half=[('f_one__3', r'^  assert forall')])
build('r3_w_req_range', 'r3', C, FZ3, skip_half=[('f_bump__0', r'^  requires forall')])
build('r3_w_loop_inv', 'r3', C, FZ3, skip_half=[('f_fill__2', r'^    invariant')])
build('r3_w_short', 'r3', C, [('f_main__4', 'v_a__0', 4, '  fz_carr(v_a__0, 1)\n')])
build('r3_vac', 'r3', C, FZ3, edit=vac('f_bump__0', 'f_look__1', 'f_fill__2', 'f_one__3', 'f_main__4'))


# row 5: a loop's automatic places
FZ5 = [('f_plain__0', 'v_a__0', 6, '  fz_carr(v_a__0, 3)\n'), ('f_lent__2', 'v_a__0', 6, '  fz_carr(v_a__0, 3)\n')]
R = 'loc(member(loc(block_of(v_a__0), k), 0), 0)'
KEPT = (f'    invariant forall k: Int :: {{ {R} }} ((0 <= k) && (k < 3)) ==> ({R}.v_int == old[lh_0]({R}.v_int))\n')


def kept(method):
    def fn(p):
        i = p.index('    invariant forall k: Int :: { loc(member(loc(block_of(v_a__0), k), 1), 0) } (((0 <= k)')
        return p[:i] + KEPT + p[i:]
    return in_method(method, fn)


build('r5', 'r5', C, FZ5, edit=kept('f_plain__0'))
build('r5_no_kept', 'r5', C, FZ5)
build('r5_w_lentkept', 'r5', C, FZ5, edit=chain(kept('f_plain__0'), kept('f_lent__2')))


def body_store(method):
    def fn(p):
        i = p.index('    v_i__1 := v_i__1 + 1\n')
        t = 'loc(member(loc(block_of(v_a__0), 1), 0), 0)'
        return (p[:i] + f'    assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))\n    {t}.v_int := 9\n'
                + p[i:])
    return in_method(method, fn)


build('r5_w_bodystore', 'r5', C, FZ5, edit=chain(kept('f_plain__0'), body_store('f_plain__0')))
build('r5_vac', 'r5', C, FZ5, edit=chain(kept('f_plain__0'), vac('f_plain__0', 'f_touch__1', 'f_lent__2')))

# row 6: two ranges over an element type whose every leaf is const
FZ6 = [('f_main__1', 'v_x__0', 4, '  fz_carr(v_x__0, 2)\n'), ('f_main__1', 'v_y__1', 8, '  fz_carr(v_y__1, 2)\n'),
       ('f_same__2', 'v_x__0', 4, '  fz_carr(v_x__0, 2)\n')]
build('r6', 'r6', (0, 1), FZ6)
build('r6_vac', 'r6', (0, 1), FZ6, edit=vac('f_two__0', 'f_main__1', 'f_same__2'))

# row 7: two arrays
FZ7 = [('f_main__1', 'v_a__0', 4, '  fz_carr(v_a__0, 2)\n'), ('f_main__1', 'v_b__1', 8, '  fz_carr(v_b__1, 2)\n')]
build('r7', 'r7', C, FZ7)
build('r7_vac', 'r7', C, FZ7, edit=vac('f_bump__0', 'f_main__1'))


# row 5b: the same for a range place under `owns_range` (f_fill): the values of the `const` leaf kept, then read after the loop
RP = 'loc(member(loc(block_of(p_p__0), k), 0), 0)'
RKEPT = (f'    invariant forall k: Int :: {{ {RP} }} ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==> '
         f'({RP}.v_int == old[lh_0]({RP}.v_int))\n')
FIRST = 'loc(member(loc(block_of(p_p__0), offset_of(p_p__0)), 0), 0)'


def range_after(kept_row):
    def fn(p):
        if kept_row:
            i = p.index('    invariant forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 1), 0) } ((((offset_of')  if False else p.index('    invariant (((((0 <= v_i__')
            p = p[:i] + RKEPT + p[i:]
        i = p.rfind('  label l_end')
        return p[:i] + f'  assert {FIRST}.v_int == old({FIRST}.v_int)\n' + p[i:]
    return in_method('f_fill__2', fn)


build('r3_loopkept', 'r3', C, FZ3, edit=range_after(True))
build('r3_loop_nokept', 'r3', C, FZ3, edit=range_after(False))
