import json,sys,collections
T=collections.defaultdict(lambda:[0,0,[]])
for fn in sys.argv[1:]:
    for l in open(fn):
        f,c,d,ok,w=json.loads(l); t=T[c]; t[0]+=1
        if ok is None: print('!!',f,c,d); continue
        if ok: t[1]+=1; t[2].append((f,d))
for c,(n,a,x) in sorted(T.items()):
    print(f"{c:28} n={n:5} accepted={a:5}", '; '.join(f"{f.split('/')[-1]}: {d}" for f,d in x[:3]) if a else '')
