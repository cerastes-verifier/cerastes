"""The twins: base run; which row fails (nested kind and level); that row dropped alone, then the peel."""
import sys,json,concurrent.futures as cf
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent))
from nested import *
env=vm.silicon_env()
(D/'peel').mkdir(exist_ok=True)
def one(t):
    c=vm.load_case(t,D/'vpr')
    if isinstance(c,str): return [t.name+' SKIP '+c]
    inf=info(c); out=[]
    def run(drop,tag):
        mut=vm.lm.Mutant('x',0,'',drops=set(drop)); text,_=vm.lm.apply(c.lines,c.map_text,mut)
        p=D/'peel'/f'{t.stem}.{tag}.vpr'; p.write_text(text)
        r=vm.run_silicon(p,env,timeout=600,jvm_opts=[]); p.unlink()
        return r
    dropped=set()
    for i in range(8):
        r=run(dropped,i)
        fl=sorted({e.line for e in r.errors})
        k,d=vm.judge(c.expected,r,c.rows)
        out.append(f'{t.name} drop{i}: dropped {[inf.get(x) for x in sorted(dropped)]} -> {k} {d} | fails {[(x,inf.get(x)) for x in fl]}')
        if k!='same': break
        new={x for x in fl if x in inf or i==0}-dropped
        if not new: break
        dropped|=new
    return out
args=sys.argv[1:]
files=[Path(a) for a in args] if args else sorted((D/'F/tests/memory/negative').glob('*.c'))
with cf.ThreadPoolExecutor(5) as pool:
    for res in pool.map(one,files):
        print('\n'.join(res),flush=True)
