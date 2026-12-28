import sys, re; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
t = load('tp_d')
K2 = 'loc(GB_K2__9(), 0)'; S0 = 'loc(GB_S0__6(), 0)'
for gp, stand, new in (('GB_gp__2', 'GB_M__1', K0), ('GB_gq__3', 'GB_M__1', K0), ('GB_gs__5', 'GB_g__4', K2), ('GB_gt__8', 'GB_MS__7', S0)):
    old = '(loc(%s(), 0).v_ptr_int == loc(%s(), 0))' % (gp, stand) if gp != 'GB_gt__8' else '(loc(%s(), 0).v_ptr_struct_0_S == loc(%s(), 0))' % (gp, stand)
    typ = 'v_ptr_struct_0_S' if gp == 'GB_gt__8' else 'v_ptr_int'
    t = inm(t, 'program_start', old, '(loc(%s(), 0).%s == %s)' % (gp, typ, new))
m = method(t, 'f_main__1')
old = '== loc(block_of(ga_M__1), offset_of(ga_M__1) + 0)'
n = m.count(old)
m = m.replace(old, '== loc(block_of(ga_K__0), offset_of(ga_K__0) + 0)')
print('main gp==M sites', n)
save('pd0', put(t, 'f_main__1', m))
t2 = put(t, 'f_main__1', m)
save('pd1_wrong', inm(t2, 'f_main__1', '((st == 2)', '((st == 3)') if False else inm(t2, 'f_main__1', '  res := 0\n', '  assert false\n  res := 0\n'))
