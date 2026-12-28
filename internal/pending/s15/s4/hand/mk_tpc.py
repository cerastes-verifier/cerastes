import sys, re; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
def gpname(t):
    return re.search(r'unique function (GB_gp__\d+)', t).group(1)
def gpstand(t):
    ps = method(t, 'program_start')
    return re.search(r'\(loc\(%s\(\), 0\)\.v_ptr_int == (loc\(GB_\w+\(\), 0\))\)' % gpname(t), ps).group(1)
def base(n):
    t = load(n); return gpK(t, gpname(t), gpstand(t))
t = base('tp_c')
for m in ('f_set_g', 'f_set_unknown', 'f_main_local'):
    if '\nmethod %s' % m in t: t = hold(t, m, 'f_use_K')
save('pc0', t)
u = base('tp_c2')
for m in ('f_set_g', 'f_set_unknown', 'f_via_value', 'f_main_value'):
    u = hold(u, m, 'f_use_K')
save('pc2', u)
save('pc3', base('tp_c3'))
