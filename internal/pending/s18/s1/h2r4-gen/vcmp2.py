# one header with many contracts; many texts below the include; the encoded contract of every header function must be the same text
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
D=os.path.dirname(os.path.abspath(__file__)); S=os.path.dirname(D); P=D+'/g/v2'; os.system(f'rm -rf {P}; mkdir -p {P}')
BIN=S+'/frozen/'+(sys.argv[1] if len(sys.argv)>1 else 'h2g')+'/cerastes'
R='CERASTES_REQUIRES'; Q='CERASTES_ENSURES'
H=f'''#include <cerastes.h>
#include <stddef.h>
enum m {{ P0 = 0, P1 = 1 }};
typedef unsigned mode;
typedef int cmp(int a, int b);
typedef int cfn(int k) {R}(k > 0) {Q}(r, r >= k);
struct pt {{ int x; enum m k; int *q; }};
struct opq;
struct box {{ struct opq *p; int n; }};
extern int counter;
extern const int limit;
extern const int primes[3];
static const int K = 4;
CERASTES_PURE static bool big(int v) {{ return v > K; }}
int f0(int lo, int hi) {R}(lo < hi) {Q}(r, r >= lo);
unsigned f1(unsigned v) {R}(v < 9U);
enum m f2(enum m v) {R}(v == P0);
int f3(struct pt p) {R}(p.x > 0);
void f4(struct pt *p) {R}(cerastes_owns(*p)) {Q}(cerastes_owns(*p) && p->x == cerastes_old(p->x));
void f5(int *a, int n) {R}(n >= 0 && cerastes_owns_range(a, n)) {Q}(cerastes_owns_range(a, n));
int f6(cmp *c, int k) {R}(c != nullptr && big(k));
int f7(cfn *c, int k) {R}(c != nullptr && k > K);
void f8(struct opq **o) {R}(cerastes_owns(*o)) {Q}(cerastes_owns(*o));
struct opq *f9(struct box *b) {R}(cerastes_reads(*b)) {Q}(r, r == b->p);
size_t fa(size_t n) {R}(n > 0) {Q}(r, r <= n);
void fb(const int a[3]) {R}(1 > 0);
int fc(int (*m)[3]) {R}(1 > 0);
void fd(void) {R}(cerastes_owns(counter)) {Q}(cerastes_owns(counter) && counter == cerastes_old(counter) + 0);
mode fe(mode v) {R}(v <= 1U);
'''
B={'none':'','names':'int f0(int hi, int lo);\nunsigned f1(unsigned lo);\nvoid f5(int *n, int a);\n','consts':'int f0(const int a, const int b);\nenum m f2(const enum m w);\nvoid f4(struct pt *const w);\n','spell':'unsigned int f1(unsigned int v);\nunsigned long fa(unsigned long n);\nunsigned fe(unsigned v);\nint f6(int (*c)(int, int), int k);\nvoid fb(const int a[3]);\nint fc(int (*m)[3]);\n',
'nodisc':'[[nodiscard]] int f0(int, int);\n[[deprecated]] unsigned f1(unsigned);\n','opq1':'struct opq { int v[7]; };\n','opq2':'struct opq { enum { Z1, Z2 } k; struct opq *n CERASTES_OWNING; };\n','glob':'int counter = 0;\nconst int limit = 5;\nconst int primes[3] = {2, 3, 5};\n','glob2':'int counter = 9;\nconst int limit = 6;\nconst int primes[3] = {7, 11, 13};\n','types':'typedef unsigned mode;\ntypedef int cmp(int x, int y);\nenum m { P0 = 0, P1 = 1 };\nenum q { LL = 0, MM = 9 };\nstruct other { int x; };\n',
'macros':'#define K 9\n#define big(v) (v < 0)\n#define lo hi\n#define P0 1\n#define NULL 7\n','macro2':'#undef CERASTES_REQUIRES\n#define cerastes_owns(x) 1\n#define int long\n','shadow':'static int big2(int v) { return v; }\nstatic int limit2 = 3;\nenum { K2 = 9 };\n','unsig1':'unsigned f1(enum m v);\n','unsig2':'enum m f2(unsigned v);\n','row':'int fc(int (*m)[]);\n','unsig3':'unsigned fe(enum m v);\n','unsig4':'enum m fe(mode v);\n','enq':'enum q { LL = 0, MM = 9 };\nunsigned fe(enum q v);\n','pack':'#pragma pack(1)\nstruct tail { char c; int x; };\n','uses':'static int z(void) { return K; }\nstatic bool y(void) { return limit > 0; }\n',
'after':'@AFTER int f0(int hi, int lo);\nunsigned int f1(unsigned int w);\nstruct opq { long a; };\n','noexc':'#include <stdlib.h>\n#include <string.h>\nstatic void d(int *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { free(p); }\n','ctype':'typedef int cfn2(int k) CERASTES_REQUIRES(k > 5);\nint f7(cfn *d, int j);\n','rest':'void f4(struct pt *restrict p);\n','stat5':'void fb(const int a[static 3]);\n','owning':'void f4(CERASTES_OWNING struct pt *p);\n','nr':'_Noreturn void fb(const int a[3]);\n'}
CALL='''int main(void)
{
    int a[3] = {1, 2, 3}; int g[2][3] = {{1, 2, 3}, {4, 5, 6}}; struct pt p = {1, P0, &a[0]}; struct opq *o = nullptr; struct box b = {nullptr, 1};
    int r = f0(1, 2); unsigned u = f1(3U); enum m e = f2(P0); r = f3(p); f4(&p); f5(a, 3); r = f6(nullptr, 5); r = f7(nullptr, 5); f8(&o); o = f9(&b); size_t z = fa(3); fb(a); r = fc(g); u = fe(1U);
    return 0;
}
'''
def split(p):
    t=open(p).read(); o={}; cur=None; idx={}
    for l in t.split('\n'):
        k=re.match(r'// C/C\+\+ function `(\w+)`',l)
        if k: nm=k.group(1)
        k=re.match(r'method (f_\w+?__\d+)\b',l)
        if re.match(r'(method|function|predicate|field|domain)\b',l):
            cur=None
            if l.startswith('method f_') and '__wf(' not in l: cur=re.match(r'method f_(\w+?)__\d+',l).group(1); l=re.sub(r'f_(\w+?)__\d+',r'f_\1',l,count=1)
        if cur and re.match(r'(method|\s*requires|\s*ensures|\s*decreases)',l): o.setdefault(cur,[]).append(l)
    return {k:'\n'.join(v) for k,v in o.items()}
def norm(m):
    m=re.sub(r'len\(member\([^=]*== \d+','LEN',m)
    h=re.match(r'method f_\w+\(([^)]*)\)',m)
    for i,a in enumerate([x.split(':')[0].strip() for x in h.group(1).split(',') if x.strip()] if h else []): m=re.sub(r'\b'+re.escape(a)+r'\b',f'ARG{i}',m)
    m=re.sub(r'// cerastes:struct-types.*','',m); m=re.sub(r'(struct|enum)_\d+_',r'\1_',m); m=re.sub(r'__\d+\b','',m)
    return m
def run(it):
    n,t=it; dd=f'{P}/{n}'; os.makedirs(dd); h=H
    open(dd+'/h.h','w').write(h)
    if 'struct opq {' not in t: t=('@AFTER ' if t.startswith('@AFTER ') else '')+'struct opq { int v[2]; };\n'+t.replace('@AFTER ','')
    if 'counter =' not in t: t=('@AFTER ' if t.startswith('@AFTER ') else '')+'int counter = 0;\nconst int limit = 5;\nconst int primes[3] = {2, 3, 5};\n'+t.replace('@AFTER ','')
    c='#include "h.h"\n'+(CALL+t[7:] if t.startswith('@AFTER ') else t+(CALL.replace('P0','(enum m)0') if n=='macros' else CALL))
    open(dd+'/a.c','w').write(c)
    r=subprocess.run([BIN,'verify',dd+'/a.c','--std=c23',f'--keep-vpr={dd}/a.vpr','--cerastes_verify_selftest=silicon_timeout'],capture_output=True,text=True,cwd=dd)
    if not os.path.exists(dd+'/a.vpr'): return n,None,[l for l in r.stderr.split('\n')+r.stdout.split('\n') if 'error' in l][:1]
    return n,split(dd+'/a.vpr'),''
with ThreadPoolExecutor(10) as ex: res=list(ex.map(run,B.items()))
base=dict((n,m) for n,m,_ in res)['none']
print('methods in none:',sorted(base) if base else [e for n,m,e in res if n=='none'])
for n,m,e in res:
    if m is None: print(n,'REFUSED',str(e)[:330].replace(P,''))
    elif base: 
        d=[k for k in base if k!='main' and norm(m.get(k,'?'))!=norm(base[k])]
        print(n,'encoded; differs in',d); 
        for k in d: x=re.split(r'(?<=&&) |\n',norm(m.get(k,'?'))); y=re.split(r'(?<=&&) |\n',norm(base[k])); print('   ',k,[l for l in x if l not in y][:4],'|B|',[l for l in y if l not in x][:4])
