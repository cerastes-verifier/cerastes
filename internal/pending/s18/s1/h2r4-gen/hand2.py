import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p2')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
SA='struct s { long a; long b; _Bool c; };\n'; SB='struct s { long a; long b; long c; };\n'
XA=SA.replace('_Bool','bool')
G='long x = %s; CERASTES_CHECK(x == 0 || x == 1); if (x != 0 && x != 1) { exit(3); }'
MK='struct s *v = malloc(sizeof(struct s)); if (v == nullptr) { return 0; } v->a = 7; v->b = 7; v->c = 7; '
RB=' CERASTES_REQUIRES(cerastes_owns_block(p))'
use='{ '+G%'p->c'+' free(p); }\n'
# reachability of a contract type and of an address
w('r_td','struct s;\ntypedef void fn(struct s *p)'+RB+';\nfn *pick(void) CERASTES_ENSURES(r, r != nullptr);\n',I+SA+'static void mine(struct s *p)'+RB+use+'fn *pick(void) { return mine; }\n',I+SB+'int main(void) { '+MK+'fn *g = pick(); g(v); return 0; }\n')
w('r_tde','enum e;\ntypedef void fn(enum e *p)'+RB+';\nfn *pick(void) CERASTES_ENSURES(r, r != nullptr);\n',I+EA+'static void mine(enum e *p)'+RB+'{ '+SW%'*p'+' free(p); }\nfn *pick(void) { return mine; }\n',I+EB+'int main(void) { enum e *v = malloc(sizeof *v); if (v == nullptr) { return 0; } *v = Z; fn *g = pick(); g(v); return 0; }\n')
w('r_mem','struct s;\ntypedef void fn(struct s *p)'+RB+';\nstruct ops { fn *f; };\nvoid reg(struct ops *o)'+rc+';\n',I+SA+'static void mine(struct s *p)'+RB+use+'void reg(struct ops *o) { o->f = mine; }\n',I+SB+'int main(void) { '+MK+'struct ops o = {nullptr}; reg(&o); o.f(v); return 0; }\n')
w('r_mark','struct s;\ntypedef void fn(CERASTES_OWNING struct s *p);\nfn *pick(void) CERASTES_ENSURES(r, r != nullptr);\n',I+SA+'static void mine(CERASTES_OWNING struct s *p) '+use+'fn *pick(void) { return mine; }\n',I+SB+'int main(void) { '+MK+'fn *g = pick(); g(v); return 0; }\n')
w('r_fnd','struct s;\ntypedef void fn(struct s *p)'+RB+';\nfn put;\n',I+SA+'void put(struct s *p) '+use,I+SB+'int main(void) { '+MK+'put(v); return 0; }\n')
w('r_addr','struct s;\nvoid put(struct s *p)'+RB+';\ntypedef void (*gp)(struct s *p);\n',I+SA+'void put(struct s *p) '+use,I+SB+'typedef void fn(struct s *p)'+RB+';\nstatic void call(fn *f, struct s *p) CERASTES_REQUIRES(f != nullptr && cerastes_owns_block(p)) { f(p); }\nint main(void) { '+MK+'call(put, v); return 0; }\n')
w('r_tab','struct s;\nvoid put(struct s *p)'+RB+';\n',I+SA+'void put(struct s *p) '+use,I+SB+'typedef void fn(struct s *p)'+RB+';\nstruct ops { fn *f; };\nstatic const struct ops T = {put};\nint main(void) { '+MK+'T.f(v); return 0; }\n')
w('r_inl','struct s;\nvoid put(struct s *p)'+RB+';\nstatic inline void fwd(struct s *p)'+RB+' { put(p); }\n',I+SA+'void put(struct s *p) '+use,I+SB+'int main(void) { '+MK+'fwd(v); return 0; }\n')
w('r_inlx','struct s;\nvoid put(s *p)'+RB+';\ninline void fwd(s *p)'+RB+' { put(p); }\n',I+XA+'void put(s *p) '+use,I+SB+'int main() { s *v = static_cast<s *>(malloc(sizeof(s))); if (v == nullptr) { return 0; } v->a = 7; v->b = 7; v->c = 7; fwd(v); return 0; }\n','cpp')
w('r_inlown','struct s;\nstatic inline struct s *id(struct s *p)'+RB+' CERASTES_ENSURES(r, r == p && cerastes_owns_block(r)) { return p; }\nstruct s *mk(void);\n',I+SA+'int main(void) { struct s *v = malloc(sizeof(struct s)); if (v == nullptr) { return 0; } struct s *q = id(v); free(q); return 0; }\n',I+SB+'int main(void) { return 0; }\n')
# macros of the header that complete a type in the primary file
for n,HH,ua,ub in (('m_st','struct s;\n#define DEF_S(T) struct s { long a; long b; T c; }\nvoid take(struct s v);\n','DEF_S(_Bool);\n','DEF_S(long);\n'),('m_en','enum e;\n#define DEF_E(...) enum e { __VA_ARGS__ }\nvoid take(enum e v);\n','DEF_E(A = 0, B = 1);\n','DEF_E(X = 0, Y = 1, Z = 7);\n'),('m_tag','struct s;\n#define TAG struct s\nvoid take(struct s v);\n','TAG { long a; long b; _Bool c; };\n','TAG { long a; long b; long c; };\n'),('m_ex','enum e;\n#define E_AB enum e { A = 0, B = 1 }\n#define E_Z enum e { X = 0, Y = 1, Z = 7 }\nvoid take(enum e v);\n','E_AB;\n','E_Z;\n')):
    bd=G%'v.c' if 's' in n[2:3] or n=='m_tag' else SW%'v'
    arg='struct s v = {7, 7, 7}; take(v);' if 'struct' in HH else 'take(Z);'
    w(n,HH,I+ua+'void take('+('struct s' if 'struct' in HH else 'enum e')+' v) { '+bd+' }\n',ub+'int main(void) { '+arg+' return 0; }\n')
w('m_enperm','enum e;\n#define E_AB enum e { A = 0, B = 1 }\n#define E_Z enum e { X = 0, Y = 1, Z = 7 }\nvoid put(enum e *p) CERASTES_REQUIRES(cerastes_owns_block(p));\n',I+'E_AB;\nvoid put(enum e *p) { '+SW%'*p'+' free(p); }\n',I+'E_Z;\nint main(void) { enum e *v = malloc(sizeof *v); if (v == nullptr) { return 0; } *v = Z; put(v); return 0; }\n')
w('m_d','enum e { A = 0, B = 1 };\n#define DECL void take(enum e v)\nvoid take(unsigned v);\n',I+'DECL { '+SW%'v'+' }\n','int main(void) { take(7U); return 0; }\n')
w('m_d2','enum e { A = 0, B = 1 };\n#define DECLT(T) void take(T v)\nDECLT(unsigned);\n',I+'DECLT(enum e) { '+SW%'v'+' }\n','int main(void) { take(7U); return 0; }\n')
# extern "C" in two namespaces
C3=' CERASTES_ENSURES(r, r == 3)'
chk='int main() { int v = n::cap(); CERASTES_CHECK(v == 3); return v == 3 ? 0 : 3; }\n'
w('ec_ns','namespace n { extern "C" int cap()'+C3+'; }\n','namespace m { extern "C" int cap() { return 4; } }\n',chk,'cpp')
w('ec_gl','namespace n { extern "C" int cap()'+C3+'; }\n','extern "C" int cap() { return 4; }\n',chk,'cpp')
w('ec_gl2','extern "C" int cap()'+C3+';\nnamespace n { using ::cap; }\n','namespace m { extern "C" int cap() { return 4; } }\n',chk,'cpp')
w('ec_par','extern "C" int cap(unsigned v)'+C3+';\n','enum e { A, B };\nnamespace m { extern "C" int cap(e v) { return 4; } }\n','int main() { int v = cap(7U); CERASTES_CHECK(v == 3); return v == 3 ? 0 : 3; }\n','cpp')
w('ec_par2','extern "C" int cap(unsigned v)'+C3+';\n','enum e { A, B };\nextern "C" int cap(e v) { return 4; }\n','int main() { int v = cap(7U); CERASTES_CHECK(v == 3); return v == 3 ? 0 : 3; }\n','cpp')
w('ec_mang','int cap()'+C3+';\n','extern "C" int _Z3capv() { return 4; }\n','int main() { int v = cap(); CERASTES_CHECK(v == 3); return v == 3 ? 0 : 3; }\n','cpp')
w('ec_var','namespace n { extern "C" int g; }\nvoid f() CERASTES_REQUIRES(cerastes_owns(n::g));\n','extern "C" int g; int g = 0;\nvoid f() { }\n','int main() { return 0; }\n','cpp')
w('ec_ovl','namespace n { extern "C" void take(unsigned v) CERASTES_REQUIRES(true); }\n',I+EA+'extern "C" void take(e v) { '+SW%'v'+' }\n','int main() { n::take(7U); return 0; }\n','cpp')
# internal linkage in C++ through an inline function
w('od_pure','CERASTES_PURE static int helper();\nCERASTES_PURE inline int get() { return helper(); }\n','static int helper() { return 3; }\nint other() { return get(); }\n','static int helper() { return 4; }\nint main() { int v = get(); CERASTES_CHECK(v == 4); return v == 4 ? 0 : 3; }\n','cpp')
w('od_anon','namespace { extern const int N; }\nint cap() CERASTES_ENSURES(r, r == N);\n','namespace { const int N = 3; }\nint cap() { return 3; }\n','namespace { const int N = 4; }\nint main() { int v = cap(); CERASTES_CHECK(v == 4); return v == 4 ? 0 : 3; }\n','cpp')
w('od_sdm','struct q { static const int N; };\nint cap() CERASTES_ENSURES(r, r == q::N);\n','const int q::N = 3;\nint cap() { return 3; }\n','int main() { int v = cap(); return v == 3 ? 0 : 3; }\n','cpp')
# contracts and markers that the definition adds
w('c_add','void h(int k) CERASTES_REQUIRES(k > 0);\n',I+'void h(int k) CERASTES_REQUIRES(k > 5) { CERASTES_CHECK(k > 5); if (k <= 5) { exit(3); } }\n','int main(void) { h(1); return 0; }\n')
w('c_adde','int h(int k) CERASTES_REQUIRES(k > 0);\n',I+'int h(int k) CERASTES_ENSURES(r, r > 0) { CERASTES_CHECK(k > 0); return k; }\n','int main(void) { return h(1); }\n')
w('c_addt','typedef void cfn(int k) CERASTES_REQUIRES(k > 5);\nvoid h(int k) CERASTES_REQUIRES(k > 0);\n',I+'cfn h;\nvoid h(int k) { CERASTES_CHECK(k > 5); if (k <= 5) { exit(3); } }\n','int main(void) { h(1); return 0; }\n')
w('c_addtn','typedef void cfn(int k) CERASTES_REQUIRES(k > 5);\nvoid h(int k);\ntypedef void fn(int k);\nfn *pick(void) CERASTES_ENSURES(r, r != nullptr);\n',I+'cfn h;\nvoid h(int k) { CERASTES_CHECK(k > 5); if (k <= 5) { exit(3); } }\nfn *pick(void) { return h; }\n','int main(void) { pick()(1); return 0; }\n')
w('c_mark','void h(int *p) CERASTES_REQUIRES(p != nullptr);\n',I+'void h(CERASTES_OWNING int *p) { free(p); }\n','int main(void) { int v = 1; h(&v); return 0; }\n')
w('c_cvar','typedef void fn(int k);\ntypedef void cfn(int k) CERASTES_REQUIRES(k > 5);\nstruct ops { fn *f; };\nvoid reg(struct ops *o)'+rc+';\n',I+'static void mine(int k) CERASTES_REQUIRES(k > 5) { CERASTES_CHECK(k > 5); if (k <= 5) { exit(3); } }\nvoid reg(struct ops *o) { cfn *g = mine; o->f = (fn *)g; }\n','int main(void) { struct ops o = {nullptr}; reg(&o); o.f(1); return 0; }\n')
# C++: a contract type redeclared
w('x_alias','using fn = void(int k);\nstruct ops { fn *f; };\nvoid reg(ops *o)'+rc+';\n',I+'using fn = void(int k) CERASTES_REQUIRES(k > 5);\nstatic void mine(int k) CERASTES_REQUIRES(k > 5) { CERASTES_CHECK(k > 5); if (k <= 5) { exit(3); } }\nvoid reg(ops *o) { o->f = mine; }\n','int main() { ops o = {nullptr}; reg(&o); o.f(1); return 0; }\n','cpp')
# asm, module, linkage of the .c file's function under a static name
w('st_c','int cap(void)'+C3+';\n','static int cap(void) { return 4; }\n','int main(void) { return cap() == 3 ? 0 : 3; }\n')
# throw / noexcept
w('x_noex','void f() CERASTES_REQUIRES(true);\n','void f() noexcept { }\n','int main() { f(); return 0; }\n','cpp')
w('x_auto','auto f();\n','auto f() { return 1; }\n','int main() { return 0; }\n','cpp')
w('x_defarg','int f(int k) CERASTES_REQUIRES(k > 0) CERASTES_ENSURES(r, r == k);\n','int f(int k = 0);\nint f(int k) { return k; }\n','int f(int k = 2);\nint main() { return f() == 2 ? 0 : 3; }\n','cpp')
