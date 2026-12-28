import sys,re
def m(p):
    t=open(p).read().split('\n'); o={}; cur=None
    for l in t:
        k=re.match(r'method (f_[fghk]__\d+)\b(?!__wf)',l)
        if k and '__wf' not in l: cur=k.group(1); o[cur]=[]
        elif re.match(r'(method|function|field|domain|predicate|define)',l): cur=None
        if cur: o[cur].append(l)
    return {k:'\n'.join(v).strip() for k,v in o.items()}
a=[m(p) for p in sys.argv[1:]]
for k in a[0]:
    same=all(x.get(k)==a[0][k] for x in a[1:]); print('==',k,'same' if same else 'DIFFERS')
    if not same:
        for x in a: print(x.get(k)); print('--')
