"""Over the failing nested rows of each must-fail test: (1) the tool's single mutants (assert-dropped, conjunct-dropped) of each failing row;
(2) all nested rows of the failing (kind, level) dropped; (3) the peel: drop every failing nested row, run again, until the errors differ."""
import sys,json,collections,concurrent.futures as cf
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent))
from nested import *
env=vm.silicon_env()
(D/'peel').mkdir(exist_ok=True)
base={}
for l in open(D/'base.jsonl'):
    r=json.loads(l); base[r['test']]=r
def run(c,lines,maptext,path):
    path.write_text('\n'.join(lines) if isinstance(lines,list) else lines)
    r=vm.run_silicon(path,env,timeout=600,jvm_opts=[])
    path.unlink()
    return r
def one(t):
    out={'test':t.name,'steps':[]}
    b=base.get(t.name)
    if t.name.endswith('plain_pointer_beside_list.c'): return None
    if not b or not any(f['nested'] for f in b['fail']): return None
    c=vm.load_case(t,D/'vpr'); inf=info(c)
    tag=t.stem
    failing=sorted({f['line'] for f in b['fail'] if f['nested']})
    basem=c.expected
    def step(what,drop,edits=None):
        mut=vm.lm.Mutant('x',min(drop) if drop else 0,what,drops=set(drop),edits=edits or {})
        text,_=vm.lm.apply(c.lines,c.map_text,mut)
        r=run(c,text,None,D/'peel'/f'{tag}.{len(out["steps"])}.vpr')
        kind,detail=vm.judge(basem,r,c.rows)
        fl=sorted({e.line for e in r.errors})
        out['steps'].append({'what':what,'n':len(drop),'result':kind,'detail':detail,'fail':[[x,inf.get(x),c.lines[x-1].strip()[:100]] for x in fl]})
        return kind,fl
    for n in failing:
        step(f'single {inf[n]} L{n}',{n})
        for cls,desc,new in vm.body_variants(vm.CHECK_LINE_RE.match(c.lines[n-1]).group(3),vm.CHECK_LINE_RE.match(c.lines[n-1]).group(1),'assert'):
            if cls=='conjunct-dropped': step(f'conjunct {desc} {inf[n]} L{n}',set(),{n:new})
    for k,lv in sorted({(inf[n][0],inf[n][1]) for n in failing}):
        step(f'all-of {k} level {lv}',{x for x,v in inf.items() if v[0]==k and v[1]==lv})
        if any(v[0]==k and v[1]!=lv for v in inf.values()):
            step(f'all-of {k} all levels',{x for x,v in inf.items() if v[0]==k})
    dropped=set(); cur=set(failing)
    for i in range(10):
        dropped|=cur
        kinds_now=sorted({str(inf[x]) for x in dropped})
        kind,fl=step(f'peel {i+1}: dropped {len(dropped)} {kinds_now}',set(dropped))
        if kind!='same': break
        # line numbers of the mutant equal the original's: lm.apply keeps the numbering
        cur={x for x in fl if x in inf}-dropped
        if not cur: break
    return out
with cf.ThreadPoolExecutor(5) as pool, open(D/'peel.jsonl','w') as out:
    for res in pool.map(one,tests()):
        if res is None: continue
        out.write(json.dumps(res)+'\n'); out.flush()
        print('##',res['test'],flush=True)
        for s in res['steps']:
            print('  ',s['what'][:150],'->',s['result'],s['detail'][:100],'| fails',[(f[0],f[1]) for f in s['fail']][:4],flush=True)
