import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/hand')
from edit import *
s=open(V+'b_bump.vpr').read()
def callee(t, op='== write / 2', store=False):
    c=cells('p_p__0',0)
    # contract clauses
    t=t.replace(f'acc({c}.v_int)',f'acc({c}.v_int, write / 2)').replace(f'acc({c}.d_int)',f'acc({c}.d_int, write / 2)')
    for f in ('v_int','d_int'):
        t=t.replace(f'assert perm({c}.{f}) == write\n',f'assert perm({c}.{f}) {op}\n')
    if store:
        t=after(t,'t__0.d_int := true\n',f'  t__0 := loc(member(v_p__0, 0), 0)\n  assert !((perm(t__0.v_int) != write) || (perm(t__0.d_int) != write))\n  t__0.v_int := 9\n')
    return t
def caller(t, var, freeze_after=None, op='>= write / 2', check0=False):
    c=cells(var,0)
    for f in ('v_int','d_int'):
        t=t.replace(f'assert perm({c}.{f}) == write\n',f'assert perm({c}.{f}) {op}\n')
    if freeze_after:
        t=after(t,freeze_after,freeze(var,0))
        t=half_exit(t,var,0)
    if check0:
        t=t.replace('  goto l_end\n','  assert false\n  goto l_end\n',1) if var=='v_s__0' else t.replace('  res := v_r__1\n','  res := v_r__1\n  assert false\n')
    return t
def build(callee_kw={}, local_kw={}, heap_kw={}):
    out=edit(s,'f_bump__0',lambda t:callee(t,**callee_kw))
    out=edit(out,'f_on_local__1',lambda t:caller(t,'v_s__0',freeze_after='t__1.d_int := true\n',**local_kw))
    out=edit(out,'f_on_heap__2',lambda t:caller(t,'v_p__0',**heap_kw))
    return out
save('b_ok', build())
save('b_w_calleestore', build(callee_kw={'store':True}))
save('b_w_callerrows_write', build(local_kw={'op':'== write'}))
save('b_w_heaprows_eqhalf', build(heap_kw={'op':'== write / 2'}))
save('b_vac_local', build(local_kw={'check0':True}))
save('b_vac_heap', build(heap_kw={'check0':True}))
