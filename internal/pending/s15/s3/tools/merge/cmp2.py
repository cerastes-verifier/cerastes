import os,sys,re
S='build/s15/s3/'; F2='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/f2/vpr'
def walk(r): return {os.path.relpath(os.path.join(x,f),r):os.path.join(x,f) for x,_,fs in os.walk(r) for f in fs if f.endswith(('.vpr','.map'))}
def n(t): return re.sub(r'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/(m4\.5e3|s15)(/build/[^\s]*?-wt)?/','@/',t)
J=walk(S+'m1/vpr'); J.update(walk(S+'m1/vl')); A=walk(F2)
df=[k for k in A if n(open(A[k]).read())!=n(open(J[k]).read())]
print('theirs, paths normalized:',len(A),'files, differ',len(df)); print('\n'.join(sorted(df)))
