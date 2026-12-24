import sys,collections
sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/scripts')
import viper_mutate as vm, random
from pathlib import Path
D=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/test-mutator-c')
W=D.parents[3]
tot=collections.Counter()
for t in sorted(list((W/'tests/memory/negative').glob('own_deep_*.c'))+list((W/'tests/long/memory/negative').glob('own_deep_*.c'))):
    c=vm.load_case(t,D/'vpr')
    if isinstance(c,str): print('skip',t.name,c); continue
    exp={(f,n) for _c,f,n in c.expected}
    tg=vm.check_rows(c.lines,c.rows,exp,c.test)
    mu=vm.generate(c.lines,tg,frozenset(['assert-dropped','guard-true','conjunct-dropped']))
    k=collections.Counter(m.cls for m in mu)
    tot.update(k)
    print(t.name,len(tg),dict(k),len(c.lines))
print(tot,sum(tot.values()))
