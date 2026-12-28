import sys; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
t = load('tp_a')
a = inm(t, 'program_start', '(loc(GB_gp__2(), 0).v_ptr_int == loc(GB_M__1(), 0))', '(loc(GB_gp__2(), 0).v_ptr_int == loc(GB_K__0(), 0))')
save('pa0', a)
save('pa1_wrong', inm(a, 'f_main__1', '(((v_c__2 == 6) ? 1 : 0) != 0)', '(((v_c__2 == 7) ? 1 : 0) != 0)'))
save('pa2_false', inm(a, 'f_main__1', '  res := 0\n', '  assert false\n  res := 0\n'))
# a3: liveness of the block stated twice, one extra K liveness row in program_start (the double row of notes/s15.md)
lv = '  ensures acc(lvloc(GB_K__0()).lv, write / 2)\n'
save('pa3_twolive', inm(a, 'program_start', lv, lv + lv))
save('pa4_twolive_false', inm(load('pa3_twolive'), 'f_main__1', '  res := 0\n', '  assert false\n  res := 0\n'))
