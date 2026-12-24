"""The hand mutants of item 18's inserted `if (guard) { unfold acc(PL(<chain>)) }`:
(a) on positives the whole `if` dropped (all chain sites at once, then each site alone); (b) on negatives one guard conjunct dropped at every chain site:
the last (`perm(PL(chain)) >= write`) and the cell one (`perm(<link cell of the chain's node>) == none`).  The verdict is the driver's: exit 0 when nothing is
reported, exit 3 when an error is unmapped or its row is `internal`, else exit 1 with the mapped errors."""
import sys,re,concurrent.futures as cf
from pathlib import Path
W=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13'); S=W/'build/s13/s1'; D=S/'test-mutator-c'
sys.path.insert(0,str(W/'scripts'))
import viper_mutate as vm
env=vm.silicon_env()
(D/'v/run').mkdir(exist_ok=True)
def sites(lines):
    """(if line, closing line, unfold argument) of every `if` whose one statement is an `unfold` over a chain (1-based)."""
    out=[]
    for i,l in enumerate(lines):
        m=re.match(r"^(\s*)if \(.*\) \{$",l)
        if m and i+2<len(lines):
            u=re.match(r"^\s*unfold acc\(PL_\w+\((.*)\), write\)$",lines[i+1])
            if u and lines[i+2]==m[1]+'}' and u[1].startswith('loc(member('): out.append((i+1,i+3,u[1]))
    return out
def conj(guard):
    """the leaves of the left-nested `&&` chain"""
    g=vm.unwrap(guard); c=vm.split_chain(g,'&&')
    if len(c)==1: return [g]
    return [x for y in c for x in conj(y)]
def run(job):
    test,mode,name,edits,drops=job
    p=S/'v3/vpr'/f'{test}.{mode}.vpr'
    lines=p.read_text().split('\n'); mt=Path(str(p)+'.map').read_text(); rows=vm.parse_map(mt)
    text,_=vm.lm.apply(lines,mt,vm.lm.Mutant('x',0,name,edits=edits,drops=drops))
    q=D/'v/run'/(Path(test).stem+f'.{mode}.'+re.sub(r'\W+','_',name)+'.vpr'); q.write_text(text)
    r=vm.run_silicon(q,env,timeout=600,jvm_opts=[])
    if r.problem and not r.errors and not r.verified: verdict=f'NO VERDICT: {r.problem}'
    elif r.verified: verdict='exit 0 (VERIFIES)'
    else:
        out=[];internal=False
        for e in r.errors:
            vid=vm.viper_id_of(e.message); hits=[h for h in rows if h.vpr_line==e.line and h.viper_id==vid]
            if not hits: internal=True; out.append(f'unmapped {vid} at V{e.line}'); continue
            for h in hits:
                internal|=h.category=='internal'; out.append(f'{h.category}@L{h.line}')
        verdict=('exit 3' if internal else 'exit 1')+' '+', '.join(sorted(set(out)))
    q.unlink()
    return f'{Path(test).name} [{mode}] {name}: {verdict}'
jobs=[]
P='tests/memory/own_via_{}.c'; N='tests/memory/negative/own_via_{}.c'
for mode in ('c23','c++20'):
    for n in ('read','tree','free_leaf'):
        t=P.format(n); lines=(S/'v3/vpr'/f'{t}.{mode}.vpr').read_text().split('\n'); ss=sites(lines)
        jobs.append((t,mode,'unmutated',{},set()))
        jobs.append((t,mode,f'all {len(ss)} chain unfolds dropped',{},{x for a,b,_ in ss for x in range(a,b+1)}))
        if len(ss)>1:
            for a,b,_ in ss: jobs.append((t,mode,f'only the chain unfold at V{a} dropped',{},set(range(a,b+1))))
    for n in ('read_freed','read_null_link','unset_link_beside_lists'):
        t=N.format(n); lines=(S/'v3/vpr'/f'{t}.{mode}.vpr').read_text().split('\n'); ss=sites(lines)
        jobs.append((t,mode,'unmutated',{},set()))
        for what in ('write','none'):
            edits={}
            for a,b,arg in ss:
                m=re.match(r"^(\s*)if \((.*)\) \{$",lines[a-1]); leaves=conj(m[2])
                if what=='write':
                    drop=[x for x in leaves if x.startswith('perm(PL_') and x.endswith('>= write')]
                else:
                    drop=[x for x in leaves if x.endswith('== none')]
                assert len(drop)==1,(t,a,what,leaves)
                keep=[x for x in leaves if x!=drop[0]]
                g=f'({keep[0]})'
                for x in keep[1:]: g=f'({g} && ({x}))'
                edits[a]=f'{m[1]}if ({g[1:-1]}) {{'
            jobs.append((t,mode,f'guard conjunct {"perm(Q) >= write" if what=="write" else "cell == none"} dropped at {len(ss)} site(s)',edits,set()))
print(len(jobs),'runs',flush=True)
with cf.ThreadPoolExecutor(5) as pool:
    for res in pool.map(run,jobs): print(res,flush=True)
