import sys,re; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/hand')
from edit import *
s=open(V+'c_arr.vpr').read()
def arr_methods():
    out='\nmethod fz_carr_item(r: Ref, n: Int)\n'
    L='loc(member(loc(block_of(r), k), 0), 0)'
    q=lambda body:f'forall k: Int :: {{ {L} }} ((0 <= k) && (k < n)) ==> {body}'
    for f in ('v_int','d_int'): out+=f'  requires {q(f"acc({L}.{f})")}\n'
    for f in ('v_int','d_int'): out+=f'  ensures {q(f"acc({L}.{f}, write / 2)")}\n'
    for f in ('v_int','d_int'): out+=f'  ensures {q(f"({L}.{f} == old({L}.{f}))")}\n'
    out+='  decreases\n{\n}\n'
    out+='\nmethod fz_arr_int(r: Ref, n: Int)\n'
    L='loc(block_of(r), k)'
    for f in ('v_int','d_int'): out+=f'  requires {q(f"acc({L}.{f})")}\n'
    for f in ('v_int','d_int'): out+=f'  ensures {q(f"acc({L}.{f}, write / 2)")}\n'
    for f in ('v_int','d_int'): out+=f'  ensures {q(f"({L}.{f} == old({L}.{f}))")}\n'
    out+='  decreases\n{\n}\n'
    return out
def rep(t,old,new,cnt=None):
    n=t.count(old)
    assert n>0,(old[:80],n)
    return t.replace(old,new)
def arr(t, freeze_=True, short=1, store_after=False):
    if freeze_:
        t=after(t,'t__3.d_int := true\n',f'  fz_carr_item(v_a__0, {2-(1-short)})\n')
    Lq='loc(member(loc(block_of(v_a__0), k), 0), 0)'
    for f in ('v_int','d_int'):
        for w in ('assert','exhale'):
            old=f'{w} forall k: Int :: {{ {Lq} }} ((0 <= k) && (k < 2)) ==> acc({Lq}.{f})\n'
            new=f'{w} forall k: Int :: {{ {Lq} }} ((0 <= k) && (k < 2)) ==> acc({Lq}.{f}, write / 2)\n'
            t=rep(t,old,new)
    exact=f'  assert forall k: Int :: {{ {Lq} }} ((0 <= k) && (k < 2)) ==> (perm({Lq}.v_int) == write / 2)\n'
    t=t.replace('  assert perm(lvloc(block_of(v_a__0)).lv) == write\n',exact+'  assert perm(lvloc(block_of(v_a__0)).lv) == write\n')
    if store_after:
        t=after(t,'t__4.d_int := true\n','  t__4 := loc(member(loc(block_of(v_a__0), offset_of(v_a__0) + 1), 0), 0)\n  assert !((perm(t__4.v_int) != write) || (perm(t__4.d_int) != write))\n  t__4.v_int := 9\n')
    return t
def tags(t, store_after=False):
    t=t.replace('  var t__7: Ref\n','  var t__7: Ref\n  var fz__0: Ref\n')
    t=after(t,'t__4.d_int := true\n','  fz__0 := loc(member(v_s__0, 0), 0)\n  fz_arr_int(fz__0, 4)\n')
    for n in ('t__6','t__7'):
        L=f'loc(block_of({n}), k)'
        for f in ('v_int','d_int'):
            for w in ('assert','exhale'):
                t=rep(t,f'{w} forall k: Int :: {{ {L} }} ((0 <= k) && (k < 4)) ==> acc({L}.{f})\n',f'{w} forall k: Int :: {{ {L} }} ((0 <= k) && (k < 4)) ==> acc({L}.{f}, write / 2)\n')
        ex=f'  assert perm(loc(block_of({n}), 0).v_int) == write / 2\n'
        i=t.index(f'  {n} := loc(member(v_s__0, 0), 0)\n'); j=t.index('  assert perm(lvloc',i)
        t=t[:j]+ex+t[j:]
    if store_after:
        t=after(t,'t__5.d_int := true\n','  t__5 := loc(member(v_s__0, 0), 2)\n  assert !((perm(t__5.v_int) != write) || (perm(t__5.d_int) != write))\n  t__5.v_int := 9\n')
    return t
def nested(t, anchor_member='loc(member(member(v_o__0, 0), 0), 0)'):
    return t
def leaf_local(t, base, ci, anchor):
    c=f'loc(member({base}, {ci}), 0)'
    t=after(t,anchor,freeze(base,ci))
    return half_exit(t,base,ci)
def byval(t):
    return leaf_local(t,'v_p__0',0,'t__1.d_int := true\n')
def copy(t):
    return leaf_local(t,'v_t__1',0,'t__1.d_int := true\n')
def build(arr_kw={}, tags_kw={}, do=('arr',)):
    out=s
    if 'arr' in do: out=edit(out,'f_arr__0',lambda t:arr(t,**arr_kw))
    if 'tags' in do: out=edit(out,'f_tags__1',lambda t:tags(t,**tags_kw))
    if 'byval' in do: out=edit(out,'f_byval__3',byval)
    if 'copy' in do: out=edit(out,'f_copy__4',copy)
    return out+arr_methods()
save('d_all', build(do=('arr','tags','byval','copy')))
save('d_arr_w_store', build(arr_kw={'store_after':True}))
save('d_arr_w_short', build(arr_kw={'short':0}))
save('d_arr_w_nofreeze', build(arr_kw={'freeze_':False}))
save('d_tags_w_store', build(tags_kw={'store_after':True}, do=('tags',)))
def nested2(t, store=False):
    c='loc(member(loc(member(v_o__0, 0), 0), 0), 0)'
    fz=(f'  assert !((perm({c}.v_int) != write) || (perm({c}.d_int) != write))\n'
        f'  exhale acc({c}.v_int, write / 2) && acc({c}.d_int, write / 2)\n')
    t=after(t,'t__2.d_int := true\n',fz)
    t=rep(t,f'assert !((perm({c}.v_int) != write) || (perm({c}.d_int) != write))\n  assert !(',f'assert !((perm({c}.v_int) != write / 2) || (perm({c}.d_int) != write / 2))\n  assert !(')
    t=rep(t,f'acc({c}.v_int) && acc({c}.d_int)',f'acc({c}.v_int, write / 2) && acc({c}.d_int, write / 2)')
    if store:
        t=after(t,'t__4.d_int := true\n',f'  t__4 := {c}\n  assert !((perm(t__4.v_int) != write) || (perm(t__4.d_int) != write))\n  t__4.v_int := 9\n')
    return t
save('d_nested', edit(s,'f_nested__2',nested2))
save('d_nested_w_store', edit(s,'f_nested__2',lambda t:nested2(t,True)))
