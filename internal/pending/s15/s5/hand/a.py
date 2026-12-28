import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/hand')
from edit import *
s=open(V+'a_local.vpr').read()
c0=cells('v_s__0',0); c1=cells('v_s__0',1)
def m0(t, do_freeze=True, share_exit=True, wrong_leaf=False, store=False, check0=False):
    anchor='t__1.d_int := true\n'
    if do_freeze: t=after(t,anchor,freeze('v_s__0',0))
    if store:
        a2='t__2.d_int := true\n'
        t=after(t,a2,f'  t__2 := {c0}\n  assert !((perm(t__2.v_int) != write) || (perm(t__2.d_int) != write))\n  t__2.v_int := 7\n')
    if share_exit: t=half_exit(t,'v_s__0',1 if wrong_leaf else 0)
    if check0: t=t.replace('  goto l_end\n','  assert false\n  goto l_end\n',1)
    return t
save('a_ok', edit(s,'f_main__0',lambda t:m0(t)))
save('a_w_store', edit(s,'f_main__0',lambda t:m0(t,store=True)))
save('a_w_exitwrite', edit(s,'f_main__0',lambda t:m0(t,share_exit=False)))
save('a_w_wrongleaf', edit(s,'f_main__0',lambda t:m0(t,wrong_leaf=True)))
save('a_w_nofreeze', edit(s,'f_main__0',lambda t:m0(t,do_freeze=False)))
save('a_silent_nofreeze_noshare', edit(s,'f_main__0',lambda t:m0(t,do_freeze=False,share_exit=False)))
save('a_vac', edit(s,'f_main__0',lambda t:m0(t,check0=True)))
