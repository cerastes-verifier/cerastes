"""The nested offset-0 row behind the store check: drop the failing row(s) of the past-end program, one round at a time."""
import sys
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent))
from nested import *
env=vm.silicon_env()
base=D/'vpr/build/s13/s1/test-mutator-c/F/tests/memory/negative/own_deep_payload_past_end.c.c23.vpr'
lines=base.read_text().split('\n'); mt=Path(str(base)+'.map').read_text()
rows=vm.parse_map(mt); inf=info(vm.Case('x','c23',lines,mt,rows,set()))
dropped=set()
for i in range(4):
    text,_=vm.lm.apply(lines,mt,vm.lm.Mutant('x',0,'',drops=set(dropped)))
    p=D/'peel'/f'offset.{i}.vpr'; p.write_text(text)
    r=vm.run_silicon(p,env,timeout=600,jvm_opts=[]); p.unlink()
    m,pr=vm.map_errors(r.errors,rows)
    fl=sorted({e.line for e in r.errors})
    print(f'round {i}: dropped {sorted(dropped)} -> errors {sorted((c,n) for c,_f,n in m)} {pr} | rows {[(x,inf.get(x),lines[x-1].strip()[-90:]) for x in fl]}',flush=True)
    if not fl or set(fl)<=dropped: break
    dropped|=set(fl)
