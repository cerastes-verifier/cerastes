import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
D=os.path.dirname(os.path.abspath(__file__)); S=os.path.dirname(D); P=D+'/g/vc'; os.system(f'rm -rf {P}; mkdir -p {P}')
BIN=S+'/frozen/'+(sys.argv[1] if len(sys.argv)>1 else 'h2g')+'/cerastes'
ns={}
src=open(D+'/gent.py').read(); F=eval(re.search(r"^F=(\{.*?^\})",src,re.S|re.M).group(1),{'R':'CERASTES_REQUIRES','Q':'CERASTES_ENSURES'})
s2=open(D+'/gene.py').read(); X=eval(re.search(r"^X=(\{.*?\})\nimport",s2,re.S|re.M).group(1),{'R':'CERASTES_REQUIRES','Q':'CERASTES_ENSURES','SI':'static inline'})
R='CERASTES_REQUIRES'; Q='CERASTES_ENSURES'
Y={'g1':f'TT *f(TT *p) {R}(p != nullptr) {Q}(r, r == p);','g2':f'void f(TT **o, TT *p) {R}(cerastes_owns(*o)) {Q}(cerastes_owns(*o) && *o == p);','g3':f'struct box {{ TT *p; int n; }};\nTT *f(struct box *o) {R}(cerastes_reads(*o)) {Q}(r, r == o->p);','g4':f'struct box {{ TT *p; int n; }};\nstruct box f(struct box v) {R}(v.p != nullptr);','g5':f'void f(TT **v, int n) {R}(n >= 0 && cerastes_owns_range(v, n)) {Q}(cerastes_owns_range(v, n));','g6':f'typedef TT *fn(TT *p) {R}(p != nullptr) {Q}(r, r == p);\nvoid f(fn *g) {R}(g != nullptr);','g7':f'struct nd {{ struct nd *next CERASTES_OWNING; TT *v; }};\nvoid f(struct nd *o) {R}(cerastes_owns(*o));','g8':f'struct nd {{ TT *v[4]; }};\nvoid f(struct nd *o) {R}(cerastes_owns(*o));','g9':f'void f(TT *(*p)[4]);','g10':f'void f(TT *const *p) {R}(cerastes_reads(*p));','g11':f'struct box {{ TT *p; int n; }};\nvoid f(struct box *o) {R}(cerastes_owns_block(o));','g12':f'void f(TT **o) {R}(cerastes_owns_block(o));'}
forms={**{k:v for k,v in F.items()},**{'x'+k:v.replace('enum e','TT') for k,v in X.items()},**Y}
kinds={'en':('enum e;\n','enum e',['enum e { A = 0, B = 1 };\n','enum e { X = 0, Y = 1, Z = 7 };\n','enum e { N = -5, M = 5 };\n'],'c'),
'st':('struct s;\n','struct s',['struct s { int v[2]; };\n','struct s { int v[9]; };\n','struct s { long a; struct s *next; bool c; };\n','struct s { int *q CERASTES_OWNING; };\n','struct s { enum { U, W } k; };\n'],'c'),
'xst':('struct s;\n','s',['struct s { int v[2]; };\n','struct s { int v[9]; };\n','struct s { long a; s *next; bool c; };\n'],'cpp')}
jobs=[]
for k,(pre,tt,ds,e) in kinds.items():
    for f,t in forms.items():
        h=t.replace('TT',tt)
        ls=[l for l in h.split('\n') if re.match(r'.*\bf\(',l) and 'static' not in l and l.endswith(';')]
        if not ls: continue
        m=re.sub(r'\s*CERASTES_(REQUIRES|ENSURES)\(.*$','',ls[-1]).rstrip(';')
        if e=='cpp': h=h.replace('(void)','()').replace('_Noreturn','[[noreturn]]'); m=m.replace('(void)','()')
        m=m.replace('_Noreturn ','').replace('[[noreturn]] ','')
        # a caller: the parameters of `f` are its own, under no contract
        for i,d in enumerate(ds):
            dd=f'{P}/{k}-{f}-{i}'; os.makedirs(dd); open(dd+'/h.h','w').write('#include <cerastes.h>\n'+pre+h+'\n')
            body='{ }' if re.match(r'\s*void\s+f',m) else '{ for (;;) { } }'
            open(f'{dd}/a.{e}','w').write('#include "h.h"\n'+d+m+' '+body+'\n'); jobs.append((k,f,i,dd,e))
def run(j):
    k,f,i,dd,e=j
    subprocess.run([BIN,'verify',f'{dd}/a.{e}','--std='+('c23' if e=='c' else 'c++20'),f'--keep-vpr={dd}/a.vpr','--cerastes_verify_selftest=silicon_timeout'],capture_output=True,cwd=dd)
    p=dd+'/a.vpr'
    if not os.path.exists(p): return (k,f,i,None)
    t=open(p).read(); o=[]; cur=False
    for l in t.split('\n'):
        if re.match(r'(method|function|predicate|field|domain)\b',l): cur=re.match(r'method f_f__\d+\b',l) and '__wf' not in l
        if cur and re.match(r'(method|\s*requires|\s*ensures)',l): o.append(l)
    n='\n'.join(o); raw=n
    n=re.sub(r'\(len\(member\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\) == \d+\)','LEN',n); 
    while re.search(r'\(LEN && LEN\)',n): n=n.replace('(LEN && LEN)','LEN')
    return (k,f,i,n)
with ThreadPoolExecutor(12) as ex: res=list(ex.map(run,jobs))
g={}
for k,f,i,n in res: g.setdefault((k,f),[]).append(n)
acc=sum(1 for v in g.values() if all(x for x in v)); print('forms',len(g),'with every completion encoded',acc,'no f found',sum(1 for v in g.values() if any(x=='' for x in v)))
for kf,v in g.items():
    s=set(x for x in v if x)
    if len(s)>1:
        a=list(s); print('DIFFERS',kf,[None if x is None else a.index(x) for x in v]); 
        import difflib
        for l in list(difflib.unified_diff(re.split(r'(?<=&&) ',a[0]),re.split(r'(?<=&&) ',a[1]),lineterm='',n=0))[3:9]: print('    ',l[:220])
    if any(x is None for x in v) and any(x for x in v): print('MIXED',kf,['-' if x is None else 'enc' for x in v])
