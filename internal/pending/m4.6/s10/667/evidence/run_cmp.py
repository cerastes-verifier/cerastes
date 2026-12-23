import sys,os,glob,collections,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from cmp import *
modes={'c23':('c',['gcc-16','clang-21']),'c++20':('x',['g++-16','clang++-21'])}
Os=['none','-O0','-O1','-O2','-O3','-Os','-Og']
res={}   # (mode,set) -> name -> info
for mode,(pre,ccs) in modes.items():
    for s in ('empty','suite','ext'):
        ce=table(f'{E}/out/e.{mode}.{s}.txt')
        ce.pop('__CERASTES__',None)
        diffs=collections.defaultdict(dict)  # name -> {(cc,O): kind}
        for cc in ccs:
            for O in Os:
                nt=table(f'{E}/nat/{pre}.{cc}.{O}.{s}.txt')
                for n in set(ce)|set(nt):
                    a=ce.get(n); b=nt.get(n)
                    if a is None and b is None: continue
                    if a is None: k='native-only'
                    elif b is None: k='cerastes-only'
                    else:
                        if norm(*a)==norm(*b): continue
                        k='value'
                    diffs[n][(cc,O)]=(k,a,b)
        res[(mode,s)]=(ce,diffs)
# write per-set tables
for (mode,s),(ce,diffs) in res.items():
    rows=[]
    for n in sorted(diffs):
        d=diffs[n]
        c=cls(n,mode)
        kinds=collections.Counter(v[0] for v in d.values())
        def val(cc,O):
            v=d.get((cc,O))
            return None if v is None else v
        pre,ccs=modes[mode]
        out={'name':n,'class':c,'kinds':dict(kinds)}
        for cc in ccs:
            for O in ('none','-O2'):
                if (cc,O) in d:
                    k,a,b=d[(cc,O)]
                else:
                    # agrees at this config
                    k,a,b='same',ce.get(n),None
                out[f'{cc}@{O}']=(k, b[1] if b else (None if k!='same' else 'same'))
        out['cerastes']=(ce[n][1] if n in ce else None, ce[n][0] if n in ce else '')
        rows.append(out)
    json.dump(rows,open(f'{E}/diff.{mode}.{s}.json','w'),indent=0,default=str)
    cnt=collections.Counter((r['class'] or 'e')[:3] for r in rows)
    print(mode,s,'differing names',len(rows),dict(cnt))
