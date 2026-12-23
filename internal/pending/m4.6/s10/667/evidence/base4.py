import sys,os,re,collections,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from cmp import *
def four(mode,s):
    if mode=='c23': nat={'gcc':f'c.gcc-16.none.{s}','clang':f'c.clang-21.none.{s}'}
    else: nat={'gcc':f'x.g++-16.none.{s}','clang':f'x.clang++-21.none.{s}','clanglc':f'x.clangxx-libcxx.none.{s}'}
    ce=table(f'{E}/out/e.{mode}.{s}.txt'); ce.pop('__CERASTES__',None)
    T={k:table(f'{E}/nat/{v}.txt') for k,v in nat.items()}
    names=set(ce)
    for t in T.values(): names|=set(t)
    rows={}
    for n in names:
        vals={'ce':ce.get(n)}
        vals.update({k:t.get(n) for k,t in T.items()})
        nv={k:(norm(*v) if v else None) for k,v in vals.items()}
        if len(set(nv.values()))==1: continue
        ref='clanglc' if mode!='c23' else 'clang'
        rows[n]=dict(vals={k:(v[1] if v else None) for k,v in vals.items()},
                     ce_eq_ref=nv['ce']==nv[ref], ce_eq_gcc=nv['ce']==nv['gcc'],ref_eq_gcc=nv[ref]==nv['gcc'],
                     ce_eq_clang=nv['ce']==nv['clang'],
                     present={k:(v is not None) for k,v in vals.items()})
    return rows
if __name__=='__main__':
    for mode in ('c23','c++20'):
        for s in ('empty','suite','ext'):
            r=four(mode,s)
            k=collections.Counter(('ce=ref' if v['ce_eq_ref'] else 'ce!=ref')+('/ce=gcc' if v['ce_eq_gcc'] else '/ce!=gcc') for v in r.values())
            print(mode,s,len(r),dict(k))
            json.dump(r,open(f'{E}/four.{mode}.{s}.json','w'),indent=0)
