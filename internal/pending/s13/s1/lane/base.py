"""One base Silicon run per own_deep negative: the failing Viper lines with their nested kind/level/place."""
import sys,json,os,concurrent.futures as cf
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent))
from nested import *
env=vm.silicon_env()
(D/'base').mkdir(exist_ok=True)
def one(t):
    c=vm.load_case(t,D/'vpr')
    if isinstance(c,str): return {'test':t.name,'skip':c}
    p=D/'base'/(t.stem+'.vpr'); p.write_text('\n'.join(c.lines))
    r=vm.run_silicon(p,env,timeout=600,jvm_opts=[])
    mapped,problems=vm.map_errors(r.errors,c.rows)
    inf=info(c)
    fail=[]
    for e in r.errors:
        fail.append({'line':e.line,'msg':e.message[:80],'nested':inf.get(e.line),'row':c.lines[e.line-1].strip()[:120]})
    return {'test':t.name,'ok':mapped==c.expected and not problems,'problem':r.problem,'problems':problems,'wall':round(r.wall,1),'cpu':round(r.cpu,1),'fail':fail}
with cf.ThreadPoolExecutor(5) as pool, open(D/'base.jsonl','w') as out:
    for res in pool.map(one,tests()):
        out.write(json.dumps(res)+'\n'); out.flush()
        print(res['test'],res.get('ok'),res.get('wall'),res.get('skip') or [(f['nested'],f['line']) for f in res.get('fail',[])],flush=True)
