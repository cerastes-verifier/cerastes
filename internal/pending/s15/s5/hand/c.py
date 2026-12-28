import sys,re; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/hand')
from edit import *
s=open(V+'b_two.vpr').read()
def callee(t, ks=(0,1), fact=False):
    for p in ('p_p__0','p_q__1'):
        for k in ks:
            c=cells(p,k)
            t=t.replace(f'acc({c}.v_int)',f'acc({c}.v_int, write / 2)').replace(f'acc({c}.d_int)',f'acc({c}.d_int, write / 2)')
            for f in ('v_int','d_int'):
                t=t.replace(f'assert perm({c}.{f}) == write\n',f'assert perm({c}.{f}) >= write / 2\n')
    if fact:
        t=t.replace('  ensures ','  requires p_p__0 != p_q__1\n  ensures ',1)
    return t
def caller_rows(t, var, ks):
    for k in ks:
        c=cells(var,k)
        for f in ('v_int','d_int'):
            t=t.replace(f'assert perm({c}.{f}) == write\n',f'assert perm({c}.{f}) >= write / 2\n')
    return t
def build(ks, fact=False, distinct_row=True, heap_free_check=True, local_freeze=True, pre_call_dist=True):
    out=edit(s,'f_f__0',lambda t:callee(t,ks,fact))
    out=edit(out,'f_heap_same__1',lambda t:caller_rows(t,'v_p__0',ks))
    def loc_(t):
        t=caller_rows(t,'v_s__0',ks)
        if local_freeze:
            anchor='t__1.d_int := true\n'
            for k in ks:
                t=after(t,anchor,freeze('v_s__0',k)) if k==ks[-1] else t
            for k in ks[:-1]:
                t=after(t,anchor,freeze('v_s__0',k))
            for k in ks: t=half_exit(t,'v_s__0',k)
        if not pre_call_dist:
            t=t.replace('  assert v_s__0 != v_s__0\n','')
        return t
    out=edit(out,'f_local_same__2',loc_)
    if not pre_call_dist:
        out=edit(out,'f_heap_same__1',lambda t:t.replace('  assert v_p__0 != v_p__0\n',''))
    return out
# all members const, then only member 0 const
save('c_allconst', build((0,1)))
save('c_allconst_fact', build((0,1),fact=True))
save('c_allconst_norows', build((0,1),pre_call_dist=False))
save('c_oneconst', build((0,)))
save('c_oneconst_norows', build((0,),pre_call_dist=False))
