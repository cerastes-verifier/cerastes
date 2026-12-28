import re, sys
D='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l/out'
def method(t,name):
    i=t.index('method f_%s__'%name); j=t.index('\n}\n',i)+3; return i,j
def sub(body, old, new, n=1):
    assert body.count(old)==n, (old, body.count(old))
    return body.replace(old,new)
t=open(D+'/ts_c.vpr').read()
i,j=method(t,'on_array'); m=t[i:j]
m=sub(m,"""  assert !(((offset_of(v_buf__1) + 0) < 0) || (len(block_of(v_buf__1)) < (offset_of(v_buf__1) + 0)))
  t__13 := loc(block_of(v_buf__1), offset_of(v_buf__1) + 0)
""","""  t__13 := v_p__2
""")
t=t[:i]+m+t[j:]
i,j=method(t,'on_table'); m=t[i:j]
m=sub(m,"""  assert !(((offset_of(ga_K__0) + 0) < 0) || (len(block_of(ga_K__0)) < (offset_of(ga_K__0) + 0)))
  t__6 := loc(block_of(ga_K__0), offset_of(ga_K__0) + 0)
""","""  t__6 := v_p__1
""")
t=t[:i]+m+t[j:]
open(D+'/c0.vpr','w').write(t)
u=open(D+'/ts_c2.vpr').read()
i,j=method(u,'on_literal'); m=u[i:j]
m=sub(m,"  t__6 := v_q__2\n","  t__6 := v_p__1\n")
u=u[:i]+m+u[j:]
open(D+'/c1.vpr','w').write(u)
for base,out in (('c0','c0_past'),('c1','c1_past')):
    w=open(D+'/%s.vpr'%base).read()
    i=w.index('method f_find__'); j=w.index('  decreases _',i); m=w[i:j]
    pat=r'\(offset_of\(res\) <= offset_of\((loc\(block_of\(p_s__0\), offset_of\(p_s__0\) \+ sl_s__0\))\)\)'
    new,n=re.subn(pat,lambda mo:'(offset_of(res) <= offset_of(%s) + 1)'%mo.group(1),m)
    print(out,n)
    open(D+'/%s.vpr'%out,'w').write(w[:i]+new+w[j:])
