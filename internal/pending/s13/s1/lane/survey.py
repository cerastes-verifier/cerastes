import sys,collections
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent))
from nested import *
tot=0; allk=collections.Counter(); expk=collections.Counter()
for t in tests():
    c=vm.load_case(t,D/'vpr')
    if isinstance(c,str): continue
    inf=info(c)
    exp={(f,n) for _c,f,n in c.expected}
    tg=set(vm.check_rows(c.lines,c.rows,exp,c.test))
    alltg=set(vm.check_rows(c.lines,c.rows,None,c.test))
    nt=[n for n in inf if n in tg]
    mu=vm.generate(c.lines,sorted(nt),frozenset(['assert-dropped','guard-true','conjunct-dropped']))
    tot+=len(mu)
    for n in inf:
        if n in alltg: allk[inf[n]]+=1
    for n in nt: expk[inf[n]]+=1
    lv=collections.Counter(v[1] for v in inf.values())
    print(t.name[9:-2],'exp',len(nt),'mut',len(mu),dict(collections.Counter(inf[n][0] for n in nt)),dict(lv), 'internal', sum(1 for n in inf if n not in alltg))
print('mutants',tot)
for k in sorted(allk): print(k,'all',allk[k],'expected',expk[k])
ik=collections.Counter()
for t in tests():
    c=vm.load_case(t,D/'vpr')
    if isinstance(c,str): continue
    inf=info(c); alltg=set(vm.check_rows(c.lines,c.rows,None,c.test))
    for n in inf:
        if n not in alltg: ik[inf[n][0]]+=1
print('internal-only kinds',ik)
