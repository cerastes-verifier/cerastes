import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'g'); os.system(f'rm -rf {P}/e; mkdir -p {P}/e')
R='CERASTES_REQUIRES'; Q='CERASTES_ENSURES'; SI='static inline'
defs={'plain':'enum e { A = 0, B = 1 };\n','obj':'enum e { A = 0, B = 1 } cur;\n','td':'typedef enum e { A = 0, B = 1 } E;\n','stat':'static enum e { A = 0, B = 1 } cur = A;\n','redecl':'enum e;\nenum e { A = 0, B = 1 };\nenum e;\n','size':'static const unsigned long SZ = sizeof(enum e { A = 0, B = 1 });\n','tail':None,'mem':'struct own { enum e { A = 0, B = 1 } k; };\n','ret':'static enum e { A = 0, B = 1 } dflt(void) { return A; }\n','tof':'typeof(enum e { A = 0, B = 1 }) zz;\n','attr':'enum [[maybe_unused]] e { A = 0, B = 1 };\n','twice':'enum e { A = 0, B = 1 };\nenum e { A = 0, B = 1 };\n','neg':'enum e { A = -1, B = 1 };\n','one':'enum e { A };\n'}
sdefs={'plain':'struct s { long a; _Bool c; };\n','obj':'struct s { long a; _Bool c; } cur;\n','td':'typedef struct s { long a; _Bool c; } S;\n','stat':'static struct s { long a; _Bool c; } cur;\n','redecl':'struct s;\nstruct s { long a; _Bool c; };\nstruct s;\n','size':'static const unsigned long SZ = sizeof(struct s { long a; _Bool c; });\n','tail':None,'ret':'static struct s { long a; _Bool c; } dflt(void) { return (struct s) {0, 0}; }\n','tof':'typeof(struct s { long a; _Bool c; }) zz;\n','mem':'struct own { struct s { long a; _Bool c; } k; };\n','twice':'struct s { long a; _Bool c; };\nstruct s { long a; _Bool c; };\n'}
hf={'v':'void f(TT v);','res':'TT f(void);','mem':'struct ops { void (*g)(TT v); };','td':'typedef TT fn(void);','blk':f'void f(TT *p) {R}(cerastes_owns_block(p));','own':f'void f(TT *p) {R}(cerastes_owns(*p));','rng':f'void f(TT *p, int n) {R}(cerastes_owns_range(p, n));'}
body={'v':'void f(TT v) { }\n','res':'int use(int k) { return k; }\n','mem':'int use(int k) { return k; }\n','td':'int use(int k) { return k; }\n','blk':'void f(TT *p) { }\n','own':'void f(TT *p) { }\n','rng':'void f(TT *p, int n) { }\n'}
n=0
def out(name,h,c):
    global n
    d=f'{P}/e/{name}'; os.makedirs(d); n+=1
    open(d+'/h.h','w').write('#include <cerastes.h>\n'+h+'\n'); open(d+'/a.c','w').write('#include "h.h"\n'+c)
for tt,pre,ds in (('enum e','enum e;\n',defs),('struct s','struct s;\n',sdefs)):
    for dn,dt in ds.items():
        for k,h in hf.items():
            b=body[k].replace('TT',tt)
            c=(b+ds['plain']) if dn=='tail' else dt+b
            out(f'{tt[0]}{dn}-{k}',pre+h.replace('TT',tt),c)
# uses of the enumeration in a contract, in a specification function, in an inline body
X={'cast':f'void f(int k) {R}((enum e)k == (enum e)k);','cast2':f'void f(int k) {R}((int)(enum e)k == k);','gen':f'void f(int k) {R}(_Generic((enum e *)nullptr, enum e *: k > 0, default: false));','pval':f'CERASTES_PURE {SI} bool ok(enum e v) {{ return v == 0; }}\nvoid f(int k) {R}(k == 0);','pptr':f'CERASTES_PURE {SI} bool ok(enum e *p) {{ return *p == 0; }}\nvoid f(enum e *p) {R}(cerastes_reads(*p) && ok(p));',
'plocal':f'CERASTES_PURE {SI} bool ok(int k) {{ enum e v = (enum e)k; return v == k; }}\nvoid f(int k) {R}(ok(k));','pcast':f'CERASTES_PURE {SI} bool ok(int k) {{ return (enum e)k == k; }}\nvoid f(int k) {R}(ok(k));','fa':f'CERASTES_PURE {SI} bool ok(int i, enum e *p) {{ return p != nullptr || i > 0; }}\nvoid f(enum e *p) {R}(cerastes_forall(ok, p));',
'vb':f'void f(enum e *p) {R}(cerastes_owns_vlibc_block(p));','vbn':f'void f(enum e *p) {R}(p == nullptr || cerastes_owns_vlibc_block(p));','rr':f'void f(enum e *p, int n) {R}(cerastes_reads_range(p, n));','el':f'void f(enum e *p) {R}(cerastes_owns(p[0]));','el2':f'void f(enum e *p, int i) {R}(i == 0 && cerastes_reads(p[i]));','str':f'void f(enum e *p) {R}(cerastes_string(p));','seq':f'void f(int k) {R}(cerastes_seq_len(cerastes_seq_empty(enum e)) == 0);',
'nn':f'void f(enum e *p, enum e *q) {R}(p != q);','bool':f'void f(enum e *p) {R}(p);','not':f'void f(enum e *p) {R}(!p);','tern':f'void f(enum e *p, int k) {R}(p != nullptr ? k > 0 : k < 0);','add':f'void f(enum e *p, enum e *q) {R}(q - p == 1);','lt':f'void f(enum e *p, enum e *q) {R}(p < q);','ad':f'void f(enum e *p) {R}(&p[1] != nullptr);','cellv':f'void f(enum e **p) {R}(cerastes_owns(*p) && *p != nullptr);','cellr':f'void f(enum e **p, int n) {R}(cerastes_owns_range(p, n));','cellen':f'void f(enum e **p) {R}(cerastes_owns(*p) && cerastes_owns_block(*p));','oldp':f'void f(enum e **p) {R}(cerastes_owns(*p)) {Q}(cerastes_owns(*p) && *p == cerastes_old(*p));',
'chk':f'{SI} void g(enum e *p) {{ CERASTES_CHECK(p == nullptr || *p == *p); }}\nvoid f(enum e *p);','inb':f'{SI} int g(enum e *p) {R}(cerastes_reads(*p)) {{ return *p; }}\nvoid f(enum e *p);','inb2':f'{SI} int g(int k) {{ return (enum e)k; }}\nvoid f(enum e *p);','arrp':'void f(enum e v[]);','arrp4':'void f(enum e v[4]);','bitf':'struct b { enum e k : 3; };\nvoid f(struct b *p);','memv':'struct b { enum e k; };\nvoid f(struct b *p);','unio':'union b { enum e k; int j; };\nvoid f(union b *p);','ptrarr':'struct b { enum e *k[3]; };\nvoid f(struct b v);','rowp':'void f(enum e (*p)[3]);','rowo':f'void f(enum e (*p)[3]) {R}(cerastes_owns(*p));'}
import re
for k,h in X.items():
    l=[x for x in h.split('\n') if x.startswith('void f(')][0]; m=re.sub(r'\s*CERASTES_(REQUIRES|ENSURES)\(.*$','',l).rstrip(';')
    out('u'+k,'enum e;\n'+h,'enum e { A = 0, B = 1 };\n'+m+' { }\n')
    out('w'+k,'enum e;\n'+h,'enum e { X = 0, Y = 1, Z = 7 };\nint main(void) { return 0; }\n')
print(n)
