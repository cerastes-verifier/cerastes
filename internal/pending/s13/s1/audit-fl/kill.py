"""kill.py <S> <test...>: base run; the nested rows that fail; each failing kind dropped from every nested block; the errors compared (category @ C line)."""
import sys,re,subprocess,os,collections,time
from pathlib import Path
S=Path(sys.argv[1]); sys.path.insert(0,str(S/'audit-fl')); sys.path.insert(0,str(S/'fl1-wt/scripts'))
sys.argv=[sys.argv[0],str(S)]+sys.argv[2:]
import kinds, run_tests as rt
env=dict(os.environ)
def sil(p):
    cmd=[str(S/'tools/memrun'),'timeout','-k','10','300',*rt.silicon_command(p,env)]
    r=subprocess.run(cmd,capture_output=True,text=True,env=env); o=r.stdout+r.stderr
    Path(str(p)+'.log').write_text(o)
    ls=sorted({(int(m.group(1))) for m in re.finditer(r"\.vpr@(\d+)\.\d+",o)})
    st='ok' if 'found no errors' in o else 'errors' if re.search(r'found \d+ error',o) else f'BAD rc={r.returncode} '+o[-200:]
    return ls,st
for name in sys.argv[2:]:
    t0=time.time(); f=next(S.glob(f'f1/vpr/**/{name}.c23.vpr'))
    ls,ents,rows=kinds.nested_rows(str(f))
    def show(lines,ent): return sorted({(e[1],e[3],e[5][:90]) if len(e)>5 else tuple(e) for n in lines for e in ent.get(n,[])})
    p=S/'audit-fl/sil'/(name+'.base.vpr'); p.write_text('\n'.join(ls)); b,st=sil(p)
    fk=collections.OrderedDict((rows[n-1],n) for n in b if n-1 in rows)
    print(f"## {name}: {st}; failing lines {b}; kinds {[(n,rows.get(n-1,'root/other: '+ls[n-1].strip()[:50])) for n in b]}",flush=True)
    for x in show(b,ents): print('   base ',x,flush=True)
    for k in fk:
        keep=[i for i in range(len(ls)) if rows.get(i)!=k]; ne={j+1:ents.get(i+1,[]) for j,i in enumerate(keep)}
        q=S/'audit-fl/sil'/(name+f'.drop-{k}.vpr'); q.write_text('\n'.join(ls[i] for i in keep)); m,st2=sil(q)
        print(f"   drop all nested `{k}` rows ({len(ls)-len(keep)}): {st2}; now {show(m,ne)}  [{int(time.time()-t0)}s]",flush=True)
