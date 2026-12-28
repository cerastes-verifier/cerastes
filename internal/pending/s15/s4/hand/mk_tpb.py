import sys; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
t = load('tp_b')
old = 'loc(GB_gp__2(), 0).v_ptr_int == loc(GB_g__1(), 0)'
print('gp==g sites', t.count(old))
a = t.replace(old, 'loc(GB_gp__2(), 0).v_ptr_int == loc(GB_K__0(), 0)')
def group(src, m, kind):
    return list(dict.fromkeys(l for l in method(src, m).split('\n') if l.startswith('  %s ' % kind) and 'GB_K__0()' in l and 'len(GB_K' not in l and 'v_ptr_int' not in l))
req = group(a, 'f_f__0', 'requires'); ens = group(a, 'f_f__0', 'ensures')
print(len(req), len(ens))
def add_group(src, m):
    b = method(src, m)
    b = rep(b, '  requires (none < amt_0) && (amt_0 < write)\n', '\n'.join(req) + '\n  requires (none < amt_0) && (amt_0 < write)\n')
    b = rep(b, '  decreases\n{', '\n'.join(ens) + '\n  decreases\n{')
    return put(src, m, b)
noheld = a
a = add_group(a, 'f_only_gp__1')
save('pb0', a)
save('pb1_nogroup', noheld)
save('pb2_wrong', inm(a, 'f_only_gp__1', '((res == 6) ? 1 : 0) != 0', '((res == 5) ? 1 : 0) != 0', method(a, 'f_only_gp__1').count('((res == 6) ? 1 : 0) != 0')))
b = method(a, 'f_only_gp__1')
b2 = b.replace(' && (loc(GB_gp__2(), 0).v_ptr_int == loc(GB_K__0(), 0))', '')
assert b2 != b
save('pb3_noeq', put(a, 'f_only_gp__1', b2))
save('pb4_false', inm(a, 'f_main__2', '  res := 0\n', '  assert false\n  res := 0\n'))
