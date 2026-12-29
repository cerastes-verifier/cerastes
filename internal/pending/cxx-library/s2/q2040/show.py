import pickle,sys,re
from common import *
T=pickle.load(open(WORK/'agg.pickle','rb'))
pair=tuple(sys.argv[1].split(':'))
for st in sys.argv[2].split(','):
    names=sorted(n for n,d in T.items() if st in d.get(pair,{}))
    print('==',st,len(names))
    for n in names:
        e=T[n][pair][st]; r=e['rec']
        if r is None: print(n); continue
        print(f"{n} @{r['unit'][0] or '-'} fe={str(r['xf'])[:60]!r} cc={str(r['xc'])[:60]!r} {r['ct']} ft={'ok' if r['ft']=='ok' else r['ft'] and r['ft'][:40]} fv={'ok' if r['fv']=='ok' else r['fv'] and r['fv'][:40]}")
