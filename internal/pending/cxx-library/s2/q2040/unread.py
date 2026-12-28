import pickle,re,collections
from common import *
ok=collections.defaultdict(set); err={}
for r,spec in readers().items():
    t,res=pickle.loads((WORK/'dump'/f'{r}.pickle').read_bytes())
    for (h,p),v in res.items():
        if p=='' and h:
            if isinstance(v,str): err.setdefault(h,{})[r]=v
            else: ok[h].add(r)
allh=sorted(set(ok)|set(err))
never=[h for h in allh if not ok[h]]
fe_never=[h for h in allh if not any(r.startswith('fe.') for r in ok[h])]
print('headers',len(allh),'read by no reader',len(never),'read by no front-end reader',len(fe_never))
def cls(h):
    m=' '.join(err.get(h,{}).values())
    if 'Never use' in m or 'directly' in m: return 'target-option header that #errors when included directly'
    if re.search(r'#error',m): return 'other #error (target/offload)'
    if 'cannot open' in m or 'No such file' in m or 'file not found' in m: return 'includes a file that is absent'
    return 'other error'
c=collections.defaultdict(list)
for h in never: c[cls(h)].append(h)
for k,v in c.items(): print(len(v),k,v[:6])
x=[h for h in fe_never if ok[h]]
print('read by a compiler but by no front-end reader',len(x),x)
