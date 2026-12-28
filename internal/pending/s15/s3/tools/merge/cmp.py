import os,filecmp,sys
S='build/s15/s3/'; F2='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/f2/vpr'
def walk(r): return {os.path.relpath(os.path.join(x,f),r):os.path.join(x,f) for x,_,fs in os.walk(r) for f in fs if f.endswith(('.vpr','.map'))}
J=walk(S+'m1/vpr'); V=walk(S+'m1/vl'); J2=dict(J); J2.update({k:v for k,v in V.items()})
print('merged',len(J),'+ vlibc fixtures',len(V),'=',len(J2))
bad=0
for n,r in (('base fceea164a0',S+'base/vpr'),('ours: new and changed tests on a1',S+'m1/ours'),('theirs f2',F2)):
    A=walk(r); miss=[k for k in A if k not in J2]; df=[k for k in A if k in J2 and not filecmp.cmp(A[k],J2[k],False)]
    print(f'{n}: {len(A)} files, not in the merged tree {len(miss)}, differ {len(df)}')
    if not A: bad=1; print('  NOTHING COMPARED')
    s=sorted({k.split('.c.')[0].split('.cpp.')[0] for k in miss}); print('   missing tests:',len(s),s[:24]); print('   differ:',sorted(df)[:10])
sys.exit(bad)
