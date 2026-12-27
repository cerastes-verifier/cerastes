import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p6')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
M='int main(void) { return 0; }\n'
# array-member length facts of a pointer to a completed structure
G2='struct s;\nstruct s *get(void) CERASTES_ENSURES(r, r != nullptr);\n'
w('len1',G2,'struct s { int v[2]; };\nstatic struct s g;\nstruct s *get(void) { return &g; }\n','struct s { int v[9]; };\nint main(void) { struct s *p = get(); int *q = &p->v[8]; return q == nullptr; }\n')
w('len2',G2,'struct s { int v[2]; };\nstatic struct s g;\nstruct s *get(void) { return &g; }\n','struct s { int v[9]; };\nint main(void) { struct s *p = get(); int *q = p->v; int *z = q + 8; return z == nullptr; }\n')
w('len3',G2,'struct s { int v[2]; };\nstatic struct s g;\nstruct s *get(void) { return &g; }\n','struct s { int v[9]; };\nint main(void) { struct s *p = get(); struct s *z = p + 1; int *q = &z->v[0]; return q == nullptr; }\n')
w('len4','struct s;\nstruct box { struct s *p; };\nstruct box get(void);\n','struct s { int v[2]; };\nstatic struct s g;\nstruct box get(void) { struct box b = {&g}; return b; }\n','struct s { int v[9]; };\nint main(void) { struct box b = get(); if (b.p != nullptr) { int *q = &b.p->v[8]; } return 0; }\n')
# address of a header's static function
w('adr','static inline void id(void) { }\ntypedef void fn(void);\nfn *pick(void) CERASTES_ENSURES(r, r == id);\n','fn *pick(void) { return id; }\n','int main(void) { fn *f = pick(); CERASTES_CHECK(f == id); return f == id ? 0 : 3; }\n')
# a composite that no list has: the primary's declaration behind a use, and a third type through a typedef of a pointer
w('co1','enum e { A = 0, B = 1 };\ntypedef unsigned *up;\nvoid put(up p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p));\n',I+'typedef enum e *ep;\nstatic void before(void) { unsigned v = 7U; put(&v); }\nvoid put(ep p) { '+SW%'*p'+' }\n','int main(void) { unsigned v = 7U; put(&v); return 0; }\n')
w('co2','enum e { A = 0, B = 1 };\ntypedef void fn(unsigned v);\nfn take, take2;\n',I+'void take2(enum e v) { '+SW%'v'+' }\nvoid take(unsigned v) { }\n',M)
w('co3','enum e { A = 0, B = 1 };\nint a, (*g(void))(unsigned v);\n',I+'int (*g(void))(enum e v);\n'+M,M)
w('co4','enum e { A = 0, B = 1 };\nstruct ops { void (*f)(unsigned v); } extern const T;\nstruct ops *mk(void);\n',I+'static void mine(enum e v) { }\nstatic const struct ops U = {mine};\n'+M,M)
w('co5','enum e { A = 0, B = 1 };\nextern struct ops { void (*f)(unsigned v); } T;\n',I+'static void mine(enum e v) { '+SW%'v'+' }\nstruct ops T = {mine};\nint use(int k) { return k; }\n',M)
w('co6','enum e { A = 0, B = 1 };\ntypedef void fn(unsigned v);\nvoid run(fn *f) CERASTES_REQUIRES(f != nullptr);\n',I+'void run(fn *f) { f(7U); }\n',I+'static void mine(enum e v) { '+SW%'v'+' }\nint main(void) { run(true ? mine : mine); return 0; }\n')
w('co7','enum e { A = 0, B = 1 };\ntypedef void fn(unsigned v);\nvoid run(fn *f) CERASTES_REQUIRES(f != nullptr);\n',I+'void run(fn *f) { f(7U); }\n',I+'static void mine(enum e v) { '+SW%'v'+' }\nint main(void) { fn *g; g = mine; run(g); return 0; }\n')
w('co8','enum e { A = 0, B = 1 };\ntypedef void fn(unsigned v);\nvoid run(fn *f) CERASTES_REQUIRES(f != nullptr);\n',I+'void run(fn *f) { f(7U); }\n',I+'static void mine(enum e v);\nstatic void mine(unsigned v);\nint main(void) { run(mine); return 0; }\nstatic void mine(enum e v) { '+SW%'v'+' }\n')
w('co9','struct q { unsigned k; };\nvoid put(struct q *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p));\n',I+EA+'static void rd(enum e *p) CERASTES_REQUIRES(cerastes_reads(*p)) { '+SW%'*p'+' }\nvoid put(struct q *p) { rd(&p->k); }\n','int main(void) { struct q v = {7U}; put(&v); return 0; }\n')
w('co10','struct q { unsigned k; };\nvoid put(struct q v);\n',I+EA+'struct r { enum e k; };\nvoid put(struct q v) { enum e x = v.k; '+SW%'x'+' }\n','int main(void) { struct q v = {7U}; put(v); return 0; }\n')
# own static function redeclared: one file only
w('of1','int use(int k);\n',I+EA+'static void mine(unsigned v) CERASTES_REQUIRES(true);\nint use(int k) { mine(7U); return k; }\nstatic void mine(enum e v) { '+SW%'v'+' }\n',M)
w('of2','int use(int k);\n',I+EA+'static void mine(unsigned *v) CERASTES_REQUIRES(cerastes_owns(*v)) CERASTES_ENSURES(cerastes_owns(*v));\nint use(int k) { unsigned x = 7U; mine(&x); return k; }\nstatic void mine(enum e *v) { '+SW%'*v'+' }\n',M)
w('of3','int use(int k);\n',I+EA+'static unsigned g = 7U;\nextern enum e *mk(void);\nstatic unsigned *mine(void) CERASTES_ENSURES(r, r != nullptr);\nint use(int k) { enum e *p = mine(); return k; }\nstatic unsigned *mine(void) { return &g; }\n',M)
# the primary declares a header's function a second time, only through its own typedef of the same type, and nodiscard
w('ok1','typedef unsigned fn(unsigned v);\nunsigned f(unsigned v);\n','typedef unsigned gn(unsigned v);\ngn f;\nunsigned f(unsigned v) { return v; }\n',M)
