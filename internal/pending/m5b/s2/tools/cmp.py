import os,re,difflib,sys
B=sys.argv[1]
def norm(t):
    t=re.sub(r'\S*(bin-base|m5b/build)/','BIN/',t)
    return re.sub(r'worktrees/(s16|m5b)/','worktrees/X/',t)
for name in ('rej-out','list'):
    a=os.path.join(B,'base-'+name); b=os.path.join(B,'new-own-'+name)
    fa,fb=set(os.listdir(a)),set(os.listdir(b)); d=[]
    for f in sorted(fa&fb):
        x=norm(open(os.path.join(a,f),errors='replace').read()); y=norm(open(os.path.join(b,f),errors='replace').read())
        if x!=y: d.append((f,[l for l in difflib.unified_diff(x.splitlines(),y.splitlines(),lineterm='',n=0) if l[:1] in '+-' and l[:3] not in('+++','---')][:4]))
    print(name,len(fa&fb),'common,',len(d),'differ; only base',sorted(fa-fb)[:5],'; only new',len(fb-fa))
    for x in d[:40]: print('  ',x[0],[l[:160] for l in x[1]])
