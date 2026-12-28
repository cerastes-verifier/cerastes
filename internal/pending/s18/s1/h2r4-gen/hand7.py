import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p7')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
M='int main(void) { return 0; }\n'
SA='struct s { long a; long b; _Bool c; };\n'; SB='struct s { long a; long b; long c; };\n'
i=0
for mk in ('CERASTES_UNINIT','CERASTES_MUST_INIT','CERASTES_REF_TO_UNINIT','CERASTES_NOT_INVALIDATING','CERASTES_OWNING','CERASTES_OWNING_N(n)'):
    k=mk.split('_',1)[1].lower().replace('(n)','n')
    for t,d in (('struct s',SA),('enum e',EA)):
        f=t[0]
        n=', int n' if '(n)' in mk else ''
        w(f'mk_{f}_{k}',f'{t};\nvoid init({mk} {t} *p{n});\n',d+f'void init({mk} {t} *p{n}) {{ }}\n',M)
        w(f'mr_{f}_{k}',f'{t};\nvoid init({mk} {t} *p{n}) CERASTES_REQUIRES(p != nullptr);\n',d+f'void init({mk} {t} *p{n}) {{ }}\n',M)
        w(f'mc_{f}_{k}',f'{t};\nvoid init({mk} {t} **p{n});\n',d+f'void init({mk} {t} **p{n}) {{ }}\n',M)
        w(f'mm_{f}_{k}',f'{t};\nstruct box {{ int n; {mk} {t} *p; }};\nvoid init(struct box *o) CERASTES_REQUIRES(cerastes_owns(*o));\n',d+f'void init(struct box *o) {{ }}\n',M)
# ghost parameters and lemmas in a header
w('gh',"enum e;\nvoid f(enum e *p) CERASTES_GHOST(int k) CERASTES_REQUIRES(k > 0);\n",EA+'void f(enum e *p) { }\n',M)
w('gh2','struct s;\nvoid f(struct s *p) CERASTES_GHOST(struct s v) CERASTES_REQUIRES(p != nullptr);\n',SA+'void f(struct s *p) { }\n',M)
w('gh3','struct s;\nvoid f(struct s *p) CERASTES_GHOST(struct s *v) CERASTES_REQUIRES(cerastes_owns_block(v));\n',SA+'void f(struct s *p) { }\n',M)
w('gh4','enum e { A = 0, B = 1 };\nvoid f(int j) CERASTES_GHOST(unsigned k) CERASTES_REQUIRES(k > 0U);\n','void f(int j) CERASTES_GHOST(enum e k);\nvoid f(int j) { }\n',M)
w('gh5','enum e;\nvoid f(int j) CERASTES_GHOST(enum e k) CERASTES_REQUIRES(j > 0);\n',EA+'void f(int j) { }\n',M)
