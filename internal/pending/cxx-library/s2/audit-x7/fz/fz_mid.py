import random,re,subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2'
D=S+'/audit-x7-scratch/fz'
N,seed=int(sys.argv[1]),int(sys.argv[2])
BASE='''#define C2(a, b) a##b
#define E()
#define E2()
#define E3()
#define E4()
#define EVAL(x) x
#define EVALB(x) x
#define EVALC(x) x
#define ID(x) x
#define A2 1, 2
#define W(x) x, 2
#define CM(a, b) a, b
#define VA(...) __VA_ARGS__
#define P0(a, b, ...) a##0
#define P1(a, b, ...) b##0
#define P2(a, b, c, ...) c##0
#define PK(a, b, ...) a b##0
#define M0 W E()(1)
#define M1 CM E()(1, 2)
#define M2 M0
#define M3(x) W E()(x)
#define M4 VA E()(1, 2)
#define M5 C2 E()(A, 2)
#define M6 ID(M0)
#define M7(x) ID(x) , 3
#define M8 W E E2()()(1)
#define M9 A2'''
MID=['M0','M1','M2','M3(1)','M4','M5','M6','M7(1)','M8','M9','A2','W(1)','CM(1, 2)','VA(1, 2)','C2(A, 2)','C2(M, 0)','C2(M, 9)','ID(C2(M, 1))','ID(M3(1))','ID(A2)','W E()(1)','1','2','ID(3)','C2(1, 2)','(1, 2)']
def gcc(src,v):
    p=subprocess.run(['gcc-16','-std=c23','-undef','-nostdinc','-E','-P','-x','c','-'],input='#define SHRT_MAX %s\n'%v+src,capture_output=True,text=True)
    return None if p.returncode else re.findall(r'\w+|[^\w\s]',p.stdout.split('@@',1)[1])
def one(k):
    r=random.Random(seed*100000+k)
    n=r.randint(1,3)
    items=[r.choice(MID) for _ in range(r.randint(1,2))]
    items.insert(r.randint(0,len(items)),r.choice(['SHRT_MAX','SHRT_MAX','ID(SHRT_MAX)']))
    call='q('+', '.join(items)+')'
    inner=r.random()<.25
    lines=[BASE]
    if inner: lines.append('#define IN(q) '+call); call='IN(q)'
    for ev in ['EVAL','EVALB','EVALC'][:n]: call=ev+'('+call+')'
    lines.append('#define L(q) '+call)
    d=r.choice([n+1,n+1,n+1,n,n+2,0]) if not inner else r.choice([n+2,n+2,n+1])
    d=min(d,4)
    name=r.choice(['P0','P1','P1','P2','P2'])
    arg=name+''.join(' '+e for e in ['E','E2','E3','E4'][:d])+'()'*d
    src='\n'.join(lines); use='L(%s)'%arg
    a=gcc(src+'\n@@ '+use+'\n','111'); b=gcc(src+'\n@@ '+use+'\n','222')
    if a is None or b is None: return None
    if len([t for t in a if not t.isdigit()]) or len(a)!=1: return None
    leak=[t.replace('111','222') if t=='111' else t for t in a]!=b
    fn='%s/s%d_%d.c'%(D,seed,k)
    open(fn,'w').write('#include <cerastes.h>\n#include <limits.h>\n'+src+'\nint main(void)\n    CERASTES_ENSURES(r, r == 1)\n{\n    return '+use+' >= 0;\n}\n')
    res=[]
    for b_ in ('x8','x9'):
        p=subprocess.run([S+'/frozen/'+b_+'/cerastes','verify',os.path.basename(fn),'--cerastes_verify_selftest=silicon_timeout'],cwd=D,capture_output=True,text=True)
        t=p.stdout+p.stderr
        res.append('acc' if p.returncode==3 else 'ref' if 'config_macro_read' in t else 'other')
    if not (leak and 'acc' in res): os.remove(fn)
    return fn,leak,res
with ThreadPoolExecutor(6) as ex: out=[x for x in ex.map(one,range(N)) if x]
lk=[x for x in out if x[1]]
print('uses',len(out),'leaks',len(lk),'missed x8',sum(x[2][0]=='acc' for x in lk),'missed x9',sum(x[2][1]=='acc' for x in lk),'missed by both',sum(x[2]==['acc','acc'] for x in lk),'other',sum('other' in x[2] for x in out))
print('no leak, refused: x8',sum(x[2][0]=='ref' and not x[1] for x in out),'x9',sum(x[2][1]=='ref' and not x[1] for x in out),'either',sum('ref' in x[2] and not x[1] for x in out))
print([x[0].split('/')[-1] for x in lk if x[2]==['acc','acc']][:8]); print('x9 only',[x[0].split('/')[-1] for x in lk if x[2]==['ref','acc']][:5])
