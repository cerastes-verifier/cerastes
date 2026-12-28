import glob,re,os
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1'
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3'
def top_imp(s):
    d=0;i=0;res=[]
    while i<len(s):
        c=s[i]
        if c=='(':d+=1
        elif c==')':d-=1
        elif d==0 and s.startswith('==>',i):res.append(i)
        i+=1
    return res
found={}
for f in glob.glob(S+'/base/vpr/tests/**/*.c23.vpr',recursive=True):
    rel=os.path.relpath(f,S+'/base/vpr')[:-len('.c23.vpr')]
    if rel.startswith('tests/long') : continue
    exps=[]
    for l in open(W+'/'+rel).read().split('\n'):
        m=re.match(r'// expect: error (\S+) @ L(\d+)',l)
        if m: exps.append((m.group(1),int(m.group(2))))
    if not exps: continue
    t=open(f).read()
    if 'forall q' not in t: continue
    lines=t.split('\n')
    for row in open(f+'.map').read().split('\n'):
        if not row: continue
        p=row.split('\t'); n=int(p[0]); cat=p[2]; cl=int(p[4])
        if (cat,cl) not in exps: continue
        s=lines[n-1].strip()
        if 'forall q' not in s: continue
        kw=s.split()[0]
        found.setdefault((cat,kw),[]).append((len(t),rel,n,cl,len(exps),s.count('forall q'),len(s), p[6]))
for k in sorted(found):
    v=sorted(found[k])
    print(k,len(v))
    for x in v[:5]:
        print('    ',x[1],'vpr L%d C L%d expects=%d nq=%d len=%d'%x[2:7],'|',x[7][:90])
