import os,re,sys
R='/home/matt/Documents/cerastes/cerastes/.claude/worktrees'; S=R+'/s15/build/s15/s3'
def n(p):
    L=open(p,errors='replace').read().split('\n',1); t=L[1] if len(L)>1 else ''
    t=re.sub(re.escape(R)+r'/(s15|m4\.5e3)(/build/(s15/s3|m4\.5e3/s2)/(frozen/[A-Za-z0-9]+|[A-Za-z0-9]+-wt))?','@',t)
    t=t.replace('@/build/','@/'); return re.sub(r'/tmp/[A-Za-z0-9_.-]+','/tmp/X',t)
j=S+'/join-rej/rej-out'; J=set(os.listdir(j)); print('joined runs',len(J)); bad=0
for name,d in (('base',S+'/base/rej-out'),('ours a1 over the base tests',S+'/pa1-rej/rej-out'),('theirs f2',R+'/m4.5e3/build/m4.5e3/s2/f2/rej-out')):
    A=set(os.listdir(d)); df=[f for f in sorted(A&J) if n(f'{d}/{f}')!=n(f'{j}/{f}')]
    print(f'{name}: {len(A)} runs, in the joined {len(A&J)}, not there {len(A-J)}, texts differ {len(df)}')
    print('   not there:',sorted(A-J)[:6]); open(f'{S}/join-rej/diff-{name.split()[0]}.txt','w').write('\n'.join(df)); print('   differ:',df[:12])
