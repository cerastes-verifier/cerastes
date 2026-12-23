import sys,os,re,collections,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from cmp import *
def three(mode,s):
    pre,(g,c)=('c',('gcc-16','clang-21')) if mode=='c23' else ('x',('g++-16','clang++-21'))
    ce=table(f'{E}/out/e.{mode}.{s}.txt'); ce.pop('__CERASTES__',None)
    ng=table(f'{E}/nat/{pre}.{g}.none.{s}.txt'); nc=table(f'{E}/nat/{pre}.{c}.none.{s}.txt')
    rows={}
    for n in set(ce)|set(ng)|set(nc):
        a,b,d=ce.get(n),nc.get(n),ng.get(n)
        na=norm(*a) if a else None; nb=norm(*b) if b else None; nd=norm(*d) if d else None
        if na==nb==nd: continue
        rows[n]=dict(ce=a and a[1],cl=b and b[1],gc=d and d[1],ce_eq_cl=(na==nb),ce_eq_gc=(na==nd),cl_eq_gc=(nb==nd),p=(a and a[0],b and b[0],d and d[0]))
    return rows
if __name__=='__main__':
    for mode in ('c23','c++20'):
        for s in ('empty','suite','ext'):
            r=three(mode,s)
            k=collections.Counter(('ce=cl' if v['ce_eq_cl'] else 'ce!=cl')+('/ce=gc' if v['ce_eq_gc'] else '/ce!=gc') for v in r.values())
            print(mode,s,len(r),dict(k))
            json.dump(r,open(f'{E}/three.{mode}.{s}.json','w'),indent=0)
