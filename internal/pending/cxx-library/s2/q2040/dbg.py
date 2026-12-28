import pickle,sys,eval,collections
from common import *
eval.SPECS.update(readers())
(WORK/'eval'/'src').mkdir(exist_ok=True,parents=True)
reps=pickle.loads((WORK/'reps-fe.s16-gxx.s16.pickle').read_bytes())
unit=tuple(sys.argv[1:3]) if len(sys.argv)>2 else ('algorithm','')
recs=[r for r in reps if unit in r[3] and r[1]!=r[2]][:2000]
out=eval.do_unit((('fe.s16','gxx.s16'),unit,recs,'dbg-'))
c=collections.Counter((r['note'] or '')[:300] for r in out)
for k,v in c.most_common(8): print(v,k)
