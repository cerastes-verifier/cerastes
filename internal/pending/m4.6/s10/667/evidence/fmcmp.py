import sys,os,glob,collections,json,re
sys.path.insert(0,'.')
from cmp import *
from classify import fam
flags=[l.rstrip('\n') for l in open('flags.txt')]
res=collections.defaultdict(lambda: collections.defaultdict(list))  # name -> flagtag -> [(lang,cc,base,new)]
def load(p):
    return table(p) if os.path.exists(p) and os.path.getsize(p)>0 else None
for lang,pre,ccs in (('c','c',['gcc-16','clang-21']),('x','x',['g++-16','clang++-21'])):
    for cc in ccs:
        base=table(f'nat/{pre}.{cc}.none.suite.txt')
        for i,fl in enumerate(flags,1):
            t=load(f'fm/{pre}.{cc}.{i:02d}.txt')
            if t is None: continue
            for n in set(base)|set(t):
                a=base.get(n); b=t.get(n)
                if (a is None)!=(b is None) or (a and norm(*a)!=norm(*b)):
                    res[n][fl].append((cc,a and a[1],b and b[1]))
# Also -O levels
for lang,pre,ccs in (('c','c',['gcc-16','clang-21']),('x','x',['g++-16','clang++-21'])):
    for cc in ccs:
        base=table(f'nat/{pre}.{cc}.none.suite.txt')
        for O in ('-O0','-O1','-O2','-O3','-Os','-Og'):
            t=table(f'nat/{pre}.{cc}.{O}.suite.txt')
            for n in set(base)|set(t):
                a=base.get(n); b=t.get(n)
                if (a is None)!=(b is None) or (a and norm(*a)!=norm(*b)):
                    res[n][O].append((cc,a and a[1],b and b[1]))
out={}
for n,d in res.items():
    f=fam(n,'c++20')
    out[n]={'fam':f,'flags':{k:v for k,v in d.items()}}
json.dump(out,open('flagdep.json','w'))
print(len(out))
by=collections.Counter(v['fam'].split(':')[0]+':'+v['fam'].split(':')[1][:12] if ':' in v['fam'] else v['fam'] for v in out.values())
print(by)
for n,v in sorted(out.items()):
    if v['fam'].startswith(('e8','e4','e1','e3','e2')) or v['fam'].startswith('d:u'):
        fl=list(v['flags'])
        print(f"{n:36s} {v['fam']:30s} flags={','.join(fl[:6])}{'...' if len(fl)>6 else ''}")
