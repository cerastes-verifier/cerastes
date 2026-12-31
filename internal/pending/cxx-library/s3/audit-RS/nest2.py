# nest2.py: the values again from nest/'s pruned sources (libstdc++ only), then s2 on every type that differs.
import re,subprocess,pathlib,concurrent.futures as cf,collections,json
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
d=pathlib.Path(S+'/audit-RS/nest'); DRV=S+'/frozen/s2/cerastes'
CC={'g16':['g++-16'],'g15':['g++-15'],'cl16':['clang++-21'],'cl15':['clang++-21','--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15']}
name={}; V={k:{} for k in CC}
def job(f):
    k=f.name.split('_')[1]; exe=f.with_suffix('.exe')
    t=f.read_text(); n={int(m.group(1)):m.group(2) for m in re.finditer(r'printf\("(\d+) %zu %zu\\n", sizeof\((.*)\), alignof\(',t)}
    p=subprocess.run(CC[k]+['-std=c++20','-w','-O0',str(f),'-o',str(exe)],capture_output=True,text=True)
    if p.returncode: return k,n,{},f.name+p.stderr[:150]
    r=subprocess.run([str(exe)],capture_output=True,text=True); exe.unlink()
    return k,n,{int(x.split()[0]):tuple(x.split()[1:]) for x in r.stdout.split('\n') if x},None
fs=[f for f in sorted(d.glob('n_*.cpp')) if f.name.split('_')[1] in CC]
with cf.ThreadPoolExecutor(5) as ex:
    for k,n,v,e in ex.map(job,fs):
        name.update(n); V[k].update(v)
        if e: print('FAIL',e)
print({k:len(v) for k,v in V.items()},flush=True)
D=[i for i in sorted(name) if len({x for x in (V['g16'].get(i),V['cl16'].get(i)) if x})>1 or len({x for x in (V['g15'].get(i),V['cl15'].get(i)) if x})>1]
print('differ',len(D),flush=True)
json.dump([[name[i],{k:V[k].get(i) for k in V}] for i in D],open(d/'differ.json','w'))
PRE=open(sorted(d.glob('n_cl16_*.cpp'))[0]).read().split('\nstruct alignas(8) RowP8')[0]
def hook(ch):
    L=('#include <cerastes.h>\n'+PRE+'\ntypedef __INT64_TYPE__ RowDummy;').split('\n'); wh={}
    for i in ch: L.append('unsigned long f%d() { return sizeof(%s); }'%(i,name[i])); wh[len(L)]=i
    f=d/('d_%d.cpp'%ch[0]); f.write_text('\n'.join(L)+'\n')
    p=subprocess.run([DRV,'verify','--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr; g={}
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(str(f)),T): g.setdefault(int(m.group(1)),m.group(2))
    fe=[x for x in g.values() if '#cerastes' not in x]
    return {i:('INVALID '+fe[0] if fe else g.get(l) or 'ACCEPTED') for l,i in wh.items()}
ask=[i for i in D if 'RowP' not in name[i]]
C=collections.Counter()
with cf.ThreadPoolExecutor(5) as ex:
    for r in ex.map(hook,[ask[i:i+60] for i in range(0,len(ask),60)]):
        for i,x in r.items():
            C['(f)' if 'lay out differently' in x else x[:60]]+=1
            if 'lay out differently' not in x: print(name[i],tuple(V[k].get(i) for k in V),x[:170],flush=True)
print(C)
