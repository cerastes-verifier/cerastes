import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'g'); os.system(f'rm -rf {P}/t; mkdir -p {P}/t')
kinds={'st':('struct s;\n','struct s','struct s { long a; long b; _Bool c; };\n','s'),
'en':('enum e;\n','enum e','enum e { A = 0, B = 1 };\n','e'),
'tst':('struct s;\ntypedef struct s T;\n','T','struct s { long a; long b; _Bool c; };\n','s'),
'ten':('enum e;\ntypedef enum e T;\n','T','enum e { A = 0, B = 1 };\n','e'),
'tden':('typedef enum e T;\n','T','enum e { A = 0, B = 1 };\n','e'),
'cen':('enum e;\n','const enum e','enum e { A = 0, B = 1 };\n','e'),
'un':('union s;\n','union s','union s { long a; };\n','s'),
'fx':('enum e : int;\n','enum e','enum e : int { A = 0, B = 1 };\n','e'),
}
xk={'xst':('struct s;\n','s','struct s { long a; long b; bool c; };\n','s'),
'xec':('enum class e;\n','e','enum class e { A = 0, B = 1 };\n','e'),
'xef':('enum e : int;\n','e','enum e : int { A = 0, B = 1 };\n','e'),
'xus':('struct s;\nusing T = s;\n','T','struct s { long a; long b; bool c; };\n','s')}
R='CERASTES_REQUIRES'; Q='CERASTES_ENSURES'
# header forms over TT; the primary only completes and has a harmless function
F={
'v':'void f(TT v);','vr':f'void f(TT v) {R}(true);','res':'TT f(void);','resr':f'TT f(void) {R}(true);','v2':'void f(int k, TT v);','nr':'_Noreturn void f(TT v);',
'mem':'struct ops { void (*g)(TT v); };','memr':'struct ops { TT (*g)(void); };','memarr':'struct ops { void (*g[2])(TT v); };','mempp':'struct ops { void (**g)(TT v); };','td':'typedef void fn(TT v);','tdp':'typedef void (*fp)(TT v);','tdu':'typedef void fn(TT v);\nstruct ops { fn *g; };',
'tdc':f'typedef void fn(TT v) {R}(true);','tdr':'typedef TT fn(void);','par':'void f(void (*g)(TT v));','ret':'void (*f(int k))(TT v);','var':'extern void (*g)(TT v);','sfun':'static void f(TT v);','typeofp':'void f(typeof(TT) v);','vararr':'extern TT g[];','var1':'extern TT g;','fnarr':'extern void (*g[])(TT v);',
'in':'struct box { TT *p; };\nvoid f(struct box v);',
'ptr':'void f(TT *p);','ptrr':f'void f(TT *p) {R}(p != nullptr);','ptreq':f'void f(TT *p, TT *q) {R}(p == q);','pres':f'TT *f(void) {Q}(r, r != nullptr);',
'own':f'void f(TT *p) {R}(cerastes_owns(*p));','ownr':f'TT *f(void) {Q}(r, cerastes_owns(*r));','blk':f'void f(TT *p) {R}(cerastes_owns_block(p));','rng':f'void f(TT *p, int n) {R}(cerastes_owns_range(p, n));','rds':f'void f(TT *p) {R}(cerastes_reads(*p));','live':f'void f(TT *p) {R}(cerastes_live(p));','ownblkr':f'TT *f(void) {Q}(r, r == nullptr || cerastes_owns_block(r));',
'cond':f'void f(TT *p) {R}(p == nullptr || cerastes_owns(*p));','impl':f'void f(TT *p, int k) {R}(k == 0 || cerastes_owns_block(p));',
'cell':f'void f(TT **p) {R}(cerastes_owns(*p));','cellown':f'void f(TT **p) {R}(cerastes_owns(*p) && cerastes_owns(**p));','boxp':f'struct box {{ TT *p; }};\nvoid f(struct box *o) {R}(cerastes_owns(*o));','boxpp':f'struct box {{ TT *p; }};\nvoid f(struct box *o) {R}(cerastes_owns(*o) && cerastes_owns(*o->p));','boxo':f'struct box {{ CERASTES_OWNING TT *p; }};\nvoid f(struct box *o) {R}(cerastes_owns(*o));','boxblk':f'struct box {{ TT *p; }};\nvoid f(struct box *o) {R}(cerastes_owns(*o) && cerastes_owns_block(o->p));',
'mark':'void f(CERASTES_OWNING TT *p);','markr':'CERASTES_OWNING TT *f(void);','markn':'void f([[cerastes::owning(n)]] TT *p, int n);',
'pred':f'CERASTES_PREDICATE bool inst(TT *p) {{ return cerastes_owns_block(p); }}\nvoid f(TT *p) {R}(inst(p));','predu':'CERASTES_PREDICATE bool inst(TT *p) { return cerastes_owns_block(p); }','spec':f'CERASTES_PURE static inline bool nn(TT *p) {{ return p != nullptr; }}\nvoid f(TT *p) {R}(nn(p));',
'szo':f'void f(TT *p, unsigned long n) {R}(n == sizeof(*p));','old':f'void f(TT *p) {R}(cerastes_reads(*p)) {Q}(*p == cerastes_old(*p));','arith':f'void f(TT *p, TT *q) {R}(q == p + 1);','cst':f'void f(TT *p) {R}((void *)p != nullptr);','gen':f'void f(TT *p) {R}(_Generic(p, TT *: 1, default: 0) == 1);',
'inl':'static inline TT *id(TT *p) { return p; }','inlown':f'static inline void id(TT *p) {R}(cerastes_owns(*p)) {{ }}','inlcb':'static inline void id(void (*g)(TT v)) { }','inlblk':f'static inline void id(TT *p) {R}(cerastes_owns_block(p)) {{ }}',
'gp':'extern TT *g;','gpo':f'extern TT *g;\nvoid f(void) {R}(cerastes_owns(g));','gpoo':f'extern TT *g;\nvoid f(void) {R}(cerastes_owns(g) && cerastes_owns(*g));',
'macro':f'#define OWNED(p) {R}(cerastes_owns_block(p))',
}
n=0
for (ks,e) in ((kinds,'c'),(xk,'cpp')):
    for k,(pre,tt,defn,_) in ks.items():
        for f,t in F.items():
            for cf in (['own','def'] if (t.count('void f(')==1 and t.rstrip().endswith(';')) else ['own']):
                d=f'{P}/t/{k}-{f}-{cf}'; os.makedirs(d)
                h=t.replace('TT',tt)
                if e=='cpp': h=h.replace('(void)','()').replace('_Noreturn','[[noreturn]]').replace('typeof(','decltype(')
                body='int main(void) { return 0; }\n'
                if cf=='def':
                    import re
                    m=[l for l in h.split('\n') if 'void f(' in l][0]
                    m=re.sub(r'\s*CERASTES_(REQUIRES|ENSURES)\(.*\);$',';',m).replace('_Noreturn ','').replace('[[noreturn]] ','')
                    body=m[:-1]+' { }\n'
                if f=='macro': body=f'void f({tt} *p) OWNED(p) {{ }}\n'
                if e=='cpp': body=body.replace('main(void)','main()')
                open(d+'/h.h','w').write('#include <cerastes.h>\n'+pre+h+'\n'); open(f'{d}/a.{e}','w').write('#include "h.h"\n'+defn+body); n+=1
print(n)
