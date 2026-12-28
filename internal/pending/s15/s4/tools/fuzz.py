import random,re,subprocess,os,sys
from concurrent.futures import ThreadPoolExecutor
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4'; A=S+'/audit-p2'; D=A+'/fuzz'; os.makedirs(D,exist_ok=True)
BIN=S+'/frozen/%s/cerastes'
def gen(seed):
    r=random.Random(seed); L=[]; edge={}; ext=set(); mut={}; val=[100]
    def v(): val[0]+=1; return val[0]
    def lk_mut(n):
        # returns prefix text; marks external
        k=r.choice(['static','static','static','','','anon','decl'])
        if k in ('','decl'): ext.add(n)
        return k
    def emit(k,decl,init,const=False,cdecl=None):
        # decl: 'T name' text without linkage
        if k=='static': L.append(f'static {decl} = {init};')
        elif k=='anon': L.append(f'namespace {{ {decl} = {init}; }}')
        elif k=='': L.append(f'{decl} = {init};')
        elif k=='decl': L.append(f'extern {decl};'); L.append(f'{decl} = {init};')
        elif k=='extern': L.append(f'extern {decl} = {init};')
        elif k=='externC': L.append(f'extern "C" {{ extern {decl} = {init}; }}')
    def lk_const(n):
        k=r.choice(['static','static','','anon','extern','decl','externC'] if n[0]=='p' else ['static','static','static','','anon','extern','decl'])
        if k in ('extern','decl','externC'): ext.add(n)
        return k
    ints=[f'i{x}' for x in range(r.randint(2,4))]
    for n in ints:
        w=v(); mut[n]=w; edge[n]=[]; emit(lk_mut(n) if r.random()<.3 else 'static',f'int {n}',str(w))
    pi=[f'q{x}' for x in range(r.randint(1,2))]
    for n in pi:
        t=r.choice(ints); edge[n]=[t]; mut[n]='&'+t; emit(lk_mut(n) if r.random()<.3 else 'static',f'int *{n}','&'+t)
    mh=[f'mh{x}' for x in range(r.randint(0,2))]
    for n in mh:
        t=r.choice(ints); w=v(); edge[n]=[t]; mut[n]=w; emit(lk_mut(n) if r.random()<.3 else 'static',f'H {n}',f'{{&{t}, {w}}}')
    # read-only H, arrays of H, F (function pointer)
    ro=[]
    for x in range(r.randint(1,3)):
        n=f'c{x}'; kd=r.choice(['H','H','A','F','FA','T']); t=r.choice(ints); t2=r.choice(ints)
        if kd=='H': edge[n]=[t]; emit(lk_const(n),f'const H {n}',f'{{&{t}, 1}}')
        elif kd=='A': edge[n]=[t,t2]; emit(lk_const(n),f'const H {n}[2]',f'{{{{&{t}, 1}}, {{&{t2}, 2}}}}')
        elif kd=='F': edge[n]=[t]; emit(lk_const(n),f'const F {n}',f'{{&{t}, nop}}')
        elif kd=='FA': edge[n]=[t,t2]; emit(lk_const(n),f'const F {n}[2]',f'{{{{&{t}, nop}}, {{&{t2}, nop}}}}')
        else: edge[n]=[t,t2]; emit(lk_const(n),f'int *const {n}[2]',f'{{&{t}, &{t2}}}')
        ro.append((n,kd))
    ty={'H':'const H *','A':'const H *','F':'const F *','FA':'const F *','T':'int *const *'}
    ad=lambda n,k: n if k in('A','FA','T') else '&'+n
    gph=[]; gpf=[]
    for x in range(r.randint(1,3)):
        n=f'g{x}'; c,k=r.choice(ro); edge[n]=[c]; mut[n]=ad(c,k); emit(lk_mut(n) if r.random()<.35 else 'static',f'{ty[k]}{n}',ad(c,k))
        (gph if k in 'HA' else gpf if k in('F','FA') else []).append(n)
    for x in range(r.randint(0,2)):
        n=f'p{x}'; c,k=r.choice(ro); edge[n]=[c]; emit(lk_const(n),f'{ty[k]}const {n}',ad(c,k))
    # upper level
    up=[]
    for x in range(r.randint(0,2)):
        n=f'u{x}'; fn=r.random()<.4; T='QF' if fn else 'Q'; es=[]
        def pick(l):
            if l and r.random()<.6: z=r.choice(l); es.append(z); return '&'+z
            return 'nullptr'
        ini=f'{{{pick(gph)}, {pick(gpf)}, {pick(mh)}, {pick(pi)}, '+('nop' if fn else str(v()))+'}'
        edge[n]=es
        if r.random()<.6: emit(lk_const(n),f'const {T} {n}',ini); up.append((n,T))
        else: emit(lk_mut(n),f'{T} {n}',ini); mut[n]=None
    for x,(c,T) in enumerate(up):
        if r.random()<.7:
            if r.random()<.5: n=f'gu{x}'; edge[n]=[c]; mut[n]='&'+c; emit(lk_mut(n),f'const {T} *{n}','&'+c)
            else: n=f'pu{x}'; edge[n]=[c]; emit(lk_const(n),f'const {T} *const {n}','&'+c)
    src='#include <cerastes.h>\nstatic void nop() {}\nstruct H { int *m; int n; };\nstruct F { int *m; void (*fn)(); };\nstruct Q { const H **a; const F **b; H *h; int **i; int n; };\nstruct QF { const H **a; const F **b; H *h; int **i; void (*fn)(); };\n'+'\n'.join(L)+'\nint main() { return 0; }\n'
    unk=set(); w=list(ext)
    while w:
        n=w.pop()
        if n in unk: continue
        unk.add(n); w+=edge[n]
    return src,mut,unk
def run(seed):
    src,mut,unk=gen(seed); f=f'{D}/z{seed}.cpp'; open(f,'w').write(src); v=f'{D}/z{seed}.{TAG}.vpr'
    if os.path.exists(v): os.remove(v)
    q=subprocess.run(['nice','-n','10','timeout','120',BIN%TAG,'verify',f,'--std=c++20','--cerastes_verify_selftest=silicon_timeout','--keep-vpr='+v],capture_output=True,text=True)
    if not os.path.exists(v): return seed,'REFUSED',(re.findall(r'line \d+: error[^\n]{0,200}',q.stdout+q.stderr) or [(q.stdout+q.stderr)[:200]])[0]
    t=open(v).read(); i=t.index('method program_start'); rows=[]
    for l in t[i:].split('\n')[1:]:
        if l.startswith('method') or l.startswith('{'): break
        rows.append(l)
    rows='\n'.join(rows); bad=[]
    for n,val in mut.items():
        if val is None: continue
        if isinstance(val,int): known=re.search(r'GB_%s__\d+\(\), \d+\)\.v_int == %d\b'%(n,val),rows) is not None or re.search(r'GB_%s__\d+.{0,80}== %d\b'%(n,val),rows) is not None
        else: known=re.search(r'GB_%s__\d+\(\), 0\)\.v_\w+ == loc\(GB_%s__'%(n,val.lstrip('&')),rows) is not None
        if known and n in unk: bad.append('WRONG-KNOWN '+n)
        if not known and n not in unk: bad.append('lost '+n)
    return seed,('ok' if not bad else 'BAD'),' '.join(bad)+f' unk={len(unk&set(mut))} mut={len(mut)}'
TAG=sys.argv[1]; a,b=int(sys.argv[2]),int(sys.argv[3])
import collections; C=collections.Counter(); nk=nu=0
with ThreadPoolExecutor(6) as ex:
    for s,k,m in ex.map(run,range(a,b)):
        C[k]+=1
        if k!='ok' and C[k]<=6: print(s,k,m)
        if k!='REFUSED': x=re.search(r'unk=(\d+) mut=(\d+)',m); nu+=int(x[1]); nk+=int(x[2])-int(x[1])
print(TAG,dict(C),'objects unknown by the model',nu,'known',nk)
