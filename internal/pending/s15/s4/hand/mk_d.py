D='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l/out'
t=open(D+'/ts_d.vpr').read()
ph='((sl_s__0 <= sl_s__0) ? 1 : 0) != 0'
print('placeholders', t.count(ph))
def term(rhs): return '(sl_s__0 - (offset_of(res) - offset_of(p_s__0))) == (%s)' % rhs
def tie(u):
    i=u.index('method f_use_tail__6('); j=u.index('\n}\n',i)+3; m=u[i:j]
    old='''  assert v_s__0 != null
  assert (v_s__0 != null) ==> (perm(lvloc(block_of(v_s__0)).lv) > none)
  assert !(((offset_of(v_s__0) + v_i__1) < 0) || (len(block_of(v_s__0)) < (offset_of(v_s__0) + v_i__1)))
  t__6 := loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1)
'''
    assert m.count(old)==1; m=m.replace(old,'  t__6 := v_p__2\n')
    live='  assert (loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1) != null) ==> (perm(lvloc(block_of(loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1))).lv) > none)'
    assert m.count(live)==1; m=m.replace(live,'  assert (v_p__2 != null) ==> (perm(lvloc(block_of(v_p__2)).lv) > none)')
    return u[:i]+m+u[j:]
a=tie(t.replace(ph, term('sl_s__0 - p_i__1')))
open(D+'/d0.vpr','w').write(a)
# wrong value in the contract of tail (ensures and body): must fail in tail's body
open(D+'/d1_wrongbody.vpr','w').write(tie(t.replace(ph, term('(sl_s__0 - p_i__1) + 1'))))
# wrong value only as inhaled by the caller (the ensures of f_tail), body asserts right: caller's result check must fail
a2=a
i=a2.index('method f_tail__5('); b=a2.index('\n{',i)
head=a2[i:b]; assert head.count(term('sl_s__0 - p_i__1'))==1
a2=a2[:i]+head.replace(term('sl_s__0 - p_i__1'), term('(sl_s__0 - p_i__1) - 1'))+a2[b:]
open(D+'/d2_wrongcaller.vpr','w').write(a2)
