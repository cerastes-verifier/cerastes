import sys,re; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/hand')
from edit import *
s=open(V+'d_global.vpr').read()
c='loc(member(loc(GB_g__0(), 0), 0), 0)'
def half_clauses(t):
    return t.replace(f'acc({c}.v_int)',f'acc({c}.v_int, write / 2)').replace(f'acc({c}.d_int)',f'acc({c}.d_int, write / 2)')
def owns_fn(t,store=False):
    t=half_clauses(t)
    for f in ('v_int','d_int'):
        t=t.replace(f'assert perm({c}.{f}) == write\n',f'assert perm({c}.{f}) == write / 2\n')
    if store:
        t=after(t,'t__0.d_int := true\n',f'  t__0 := {c}\n  assert !((perm(t__0.v_int) != write) || (perm(t__0.d_int) != write))\n  t__0.v_int := 9\n')
    return t
def main_fn(t,check0=False,cond='>= write / 2'):
    for f in ('v_int','d_int'):
        t=t.replace(f'assert perm({c}.{f}) == write\n',f'assert perm({c}.{f}) {cond}\n')
    if check0: t=t.replace('  res := 0\n','  res := 0\n  assert false\n')
    return t
def build(ps=True,store=False,check0=False,cond='>= write / 2'):
    out=s
    if ps: out=edit(out,'program_start',half_clauses)
    out=edit(out,'f_use_owns__1',lambda t:owns_fn(t,store))
    out=edit(out,'f_main__3',lambda t:main_fn(t,check0,cond))
    return out
save('e_ok',build())
save('e_w_store',build(store=True))
save('e_w_progstart_write',build(ps=False))
save('e_vac',build(check0=True))
save('e_w_maineqhalf',build(cond='== write / 2'))
# silent hazard: program_start left at write, nothing else changed
save('e_silent_ps_write_store', (lambda out: out)(edit(edit(s,'f_use_owns__1',lambda t:after(t,'t__0.d_int := true\n',f'  t__0 := {c}\n  assert !((perm(t__0.v_int) != write) || (perm(t__0.d_int) != write))\n  t__0.v_int := 9\n')),'f_main__3',lambda t:t)))
def main_store(t):
    return after(t,'  program_start()\n',f'  var_dummy_placeholder\n')
def store_main(ps):
    out=s
    if ps: out=edit(out,'program_start',half_clauses)
    def m(t):
        t=t.replace('  var t__1: Int\n','  var t__1: Int\n') 
        t=after(t,'  program_start()\n',f'  assert !((perm({c}.v_int) != write) || (perm({c}.d_int) != write))\n  {c}.v_int := 9\n')
        cut=t.index('  assert loc(GB_g__0(), 0) != null')
        return t[:cut]+'  res := 0\n  goto l_end\n  assert false\n  label l_end\n}\n'
    return edit(out,'f_main__3',m)
save('f_ps_write_mainstore', store_main(False))
save('f_ps_half_mainstore', store_main(True))
