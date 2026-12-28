D='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l/out'
t=open(D+'/ts_e.vpr').read()
def in_method(u,name,old,new):
    i=u.index('method f_%s__'%name); j=u.index('\n}\n',i)+3; m=u[i:j]
    assert m.count(old)==1,(name,old,m.count(old))
    return u[:i]+m.replace(old,new)+u[j:]
for name,line in (('zero_before','    t__7 := v_s__0\n'),('zero_after','    t__7 := v_s__0\n'),('clobber_nul','    t__12 := v_s__0\n'),('zero_at_p','    t__6 := v_s__0\n')):
    t=in_method(t,name,line,line.replace('v_s__0','v_p__2'))
t=in_method(t,'array_store','    t__14 := loc(block_of(v_buf__1), offset_of(v_buf__1) + 0)\n','    t__14 := v_p__2\n')
open(D+'/e0.vpr','w').write(t)
g=in_method(t,'array_store','    t__13 := str_fz_schar(block_of(t__14), offset_of(t__14), offset_of(v_buf__1) + 8) - offset_of(t__14)\n',
            '    assert !((offset_of(t__14) < offset_of(t__8)) || ((offset_of(t__8) + t__7) < offset_of(t__14)))\n    t__13 := (offset_of(t__8) + t__7) - offset_of(t__14)\n')
open(D+'/e0_ghost.vpr','w').write(g)
# (f) vacuity: assert false after the tied call of zero_before (the call's ensures are inhaled by then)
f=in_method(t,'zero_before','    t__10 := f_strlen__11(t__7, t__6, t__9)\n','    t__10 := f_strlen__11(t__7, t__6, t__9)\n    assert false\n')
open(D+'/f0_false.vpr','w').write(f)
