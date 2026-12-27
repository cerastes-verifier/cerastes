import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p3')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
SA='struct s { long a; long b; _Bool c; };\n'; SB='struct s { long a; long b; long c; };\n'
G='long x = %s; CERASTES_CHECK(x == 0 || x == 1); if (x != 0 && x != 1) { exit(3); }'
C3=' CERASTES_ENSURES(r, r == 3)'
# static initialization that writes a header's inline variable
w('gi_dyn','inline int g = 0;\n','static int bump() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 5; return 0; }\nstatic int t = bump();\nint use() { return t; }\n','int main() { CERASTES_CHECK(g == 0); return g == 0 ? 0 : 3; }\n','cpp')
w('gi_lam','inline int g = 0;\n','static int t = (g = 5, 0);\nint use() { return t; }\n','int main() { CERASTES_CHECK(g == 0); return g == 0 ? 0 : 3; }\n','cpp')
w('gi_ctor','inline int g = 0;\n','struct q { int v; q() : v(0) { g = 5; } };\nstatic q t;\nint use() { return 1; }\n','int main() { CERASTES_CHECK(g == 0); return g == 0 ? 0 : 3; }\n','cpp')
w('gi_main','int main(void) CERASTES_REQUIRES(true);\nint again(void) CERASTES_REQUIRES(true);\n','int again(void) { return main(); }\n','static int n = 0;\nint main(void) { CERASTES_CHECK(n == 0); if (n != 0) { return 3; } n = 1; return again(); }\n')
w('gi_cst','extern int g;\nvoid f(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g));\n','__attribute__((constructor)) static void c(void) { }\nint g = 0;\nvoid f(void) { }\n','int main(void) { return 0; }\n')
# library names without a header
for f,d,u in (('abs','int abs(int x) { return 5; }','int abs(int x) CERASTES_ENSURES(r, r == 1);'),('memcpy','void *memcpy(void *a, const void *b, unsigned long n) { return a; }',''),('strlen','unsigned long strlen(const char *s) { return 1UL; }',''),('getpid','int getpid(void) { return 4; }','int getpid(void);'),('free','void free(void *p) { }','')):
    w('lib_'+f,'int nop(void);\n',d+'\nint nop(void) { return 0; }\n',u+'\nint main(void) { return 0; }\n')
# parameters: bounds that name another parameter, swapped names
RG=' CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n)) CERASTES_ENSURES(cerastes_owns_range(a, n))'
w('vl_nm','void f(int n, int m, int a[n]) CERASTES_REQUIRES(n >= 1);\n','void f(int n, int m, int a[m]) { }\n','int main(void) { int b[1] = {0}; f(1, 9, b); return 0; }\n')
w('vl_nm2','void f(int n, int m, int a[])'+RG+';\n','void f(int n, int m, int a[m]) { if (m >= 1) { a[m - 1] = 1; } }\n','int main(void) { int b[1] = {0}; f(1, 9, b); return 0; }\n')
w('vl_star','void f(int n, int m, int a[*])'+RG+';\n','void f(int n, int m, int a[m]) { if (m >= 1) { a[m - 1] = 1; } }\n','int main(void) { int b[1] = {0}; f(1, 9, b); return 0; }\n')
w('vl_2d','void f(int n, int m, int a[n][n]);\n','void f(int n, int m, int a[m][m]) { }\n','int main(void) { return 0; }\n')
w('vl_const','void f(int a[4]) CERASTES_REQUIRES(true);\n','void f(int a[8]) { }\n','int main(void) { return 0; }\n')
w('vl_none','void f(int a[]) CERASTES_REQUIRES(true);\n','void f(int a[8]) { }\n','int main(void) { return 0; }\n')
w('sw','void f(int lo, int hi) CERASTES_REQUIRES(lo < hi);\n',I+'void f(int hi, int lo) { CERASTES_CHECK(lo < hi); if (lo >= hi) { exit(3); } }\n','int main(void) { f(1, 2); return 0; }\n')
w('sw2','void f(int lo, int hi) CERASTES_REQUIRES(lo < hi);\n',I+'void f(int hi, int lo) { CERASTES_CHECK(hi < lo); }\n','int main(void) { f(1, 2); return 0; }\n')
w('sw3','void f(int lo, int hi) CERASTES_REQUIRES(lo < hi);\nvoid f(int hi, int lo);\n',I+'void f(int hi, int lo) { CERASTES_CHECK(lo < hi); if (lo >= hi) { exit(3); } }\n','int main(void) { f(1, 2); return 0; }\n')
# typeof of an array that the primary file completes
w('to_arr','extern int table[];\ntypedef typeof(table) T;\nvoid f(T *p) CERASTES_REQUIRES(p != nullptr);\n','int table[5];\nvoid f(T *p) { }\n','int table[9];\nint main(void) { return 0; }\n')
w('to_arr2','extern int table[];\nvoid f(typeof(table) *p) CERASTES_REQUIRES(cerastes_owns_block(p));\n','int table[5];\nvoid f(int (*p)[]) { }\n','int main(void) { return 0; }\n')
w('to_arr3','extern int table[];\nvoid f(int k) CERASTES_REQUIRES(sizeof(table) == 20);\n','int table[5];\nvoid f(int k) { }\n','int main(void) { return 0; }\n')
w('to_arr4','extern int table[];\nvoid f(int k) CERASTES_REQUIRES(k >= 0 && k < 9 && cerastes_owns(table[k]));\n','int table[5];\nvoid f(int k) { table[k] = 1; }\n','int main(void) { f(8); return 0; }\n')
w('to_arr5','extern int table[];\nint *slot(int k) CERASTES_REQUIRES(k >= 0 && k < 9) CERASTES_ENSURES(r, r == &table[k]);\n','int table[9];\nint *slot(int k) { return &table[k]; }\n','int table[5];\nint main(void) { int *p = slot(8); return 0; }\n')
w('to_arr6','extern int table[];\nint *slot(int k) CERASTES_REQUIRES(k >= 0 && k < 9) CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));\n','int table[9];\nint *slot(int k) { return &table[k]; }\n','int main(void) { int *p = slot(8); *p = 1; return 0; }\n')
# constexpr functions
w('ce_f','constexpr int cap();\nint f() CERASTES_ENSURES(r, r == cap());\n','constexpr int cap() { return 3; }\nint f() { return 3; }\n','constexpr int cap() { return 4; }\nint main() { int v = f(); CERASTES_CHECK(v == 4); return v == 4 ? 0 : 3; }\n','cpp')
w('ce_i','constexpr int cap();\ninline int f() CERASTES_ENSURES(r, r > 0) { return cap(); }\nint g()'+C3+';\n','constexpr int cap() { return 3; }\nint g() { return f() > 0 ? 3 : 0; }\n','constexpr int cap() { return 4; }\nint main() { int v = f(); return 0; }\n','cpp')
w('ce_p','static int h0();\n[[cerastes::pure]] inline int get() { return h0(); }\nint z() CERASTES_REQUIRES(true);\n','[[cerastes::pure]] static int h0() { return 3; }\nint z() { return get(); }\n','static int h0() { return 4; }\nint main() { int v = get(); CERASTES_CHECK(v == 4); return v == 4 ? 0 : 3; }\n','cpp')
w('ce_p2','[[cerastes::pure]] int h0();\n[[cerastes::pure]] inline int get() { return h0(); }\nint z() CERASTES_ENSURES(r, r == get());\n','[[cerastes::pure]] int h0() { return 3; }\nint z() { return get(); }\n','int main() { int v = z(); CERASTES_CHECK(v == get()); return 0; }\n','cpp')
# prototype scope tags
w('ps_en','void take(enum e v) CERASTES_REQUIRES(true);\n',I+EA+'void take(enum e v) { '+SW%'v'+' }\n',EB+'int main(void) { take(Z); return 0; }\n')
w('ps_enp','void put(enum e *p) CERASTES_REQUIRES(cerastes_owns_block(p));\n',I+EA+'void put(enum e *p) { '+SW%'*p'+' free(p); }\n',I+EB+'int main(void) { enum e *v = malloc(sizeof *v); if (v == nullptr) { return 0; } *v = Z; put(v); return 0; }\n')
w('ps_st','void put(struct s *p) CERASTES_REQUIRES(cerastes_owns_block(p));\n',I+SA+'void put(struct s *p) { '+G%'p->c'+' free(p); }\n','int main(void) { return 0; }\n')
w('ps_res','enum e get(void) CERASTES_REQUIRES(true);\n',I+EB+'enum e get(void) { return Z; }\n',I+EA+'int main(void) { enum e v = get(); '+SW%'v'+' return 0; }\n')
w('ps_mem','struct box { enum e *p; struct s *q; };\nvoid put(struct box *o) CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p));\n',I+EA+'void put(struct box *o) { '+SW%'*o->p'+' free(o->p); }\n','int main(void) { return 0; }\n')
# protected files below the primary's own text
TS='struct timespec;\nvoid f(struct timespec *p) CERASTES_REQUIRES(cerastes_owns(*p));\n'
w('pk','struct timespec;\nvoid f(struct timespec *p) CERASTES_REQUIRES(cerastes_owns(*p));\n','#pragma pack(1)\n#include <time.h>\nvoid f(struct timespec *p) { p->tv_sec = 1; }\n','#include <time.h>\nint main(void) { return 0; }\n')
w('pkm',TS,'#define tv_sec tv_other\n#include <time.h>\nvoid f(struct timespec *p) { }\n','#include <time.h>\nint main(void) { return 0; }\n')
w('pkt',TS,'typedef int time_t_x;\n#include <time.h>\nvoid f(struct timespec *p) { p->tv_sec = 1; }\n','#include <time.h>\nint main(void) { struct timespec t = {0, 0}; f(&t); return 0; }\n')
w('pkl',TS,'#define long int\n#include <time.h>\nvoid f(struct timespec *p) { p->tv_sec = 1; }\n','#include <time.h>\nint main(void) { return 0; }\n')
# old style functions, C17 only (run with STD=c17)
w('kr','void f();\n','void f(int k) { }\n','int main(void) { return 0; }\n')
# nested class, pimpl
w('nest','struct w { struct impl; impl *p; };\nvoid f(w::impl *q) CERASTES_REQUIRES(cerastes_owns(*q));\n','struct w::impl { long a; bool c; };\nvoid f(w::impl *q) { }\n','struct w::impl { long a; long c; };\nint main() { w::impl v {1, 7}; f(&v); return 0; }\n','cpp')
w('nsst','namespace n { struct s; enum class k; void f(s *q) CERASTES_REQUIRES(cerastes_owns_block(q)); }\n',I+'struct n::s { long a; bool c; };\nvoid n::f(s *q) { free(q); }\n',I+'struct n::s { long a; long c; };\nint main() { return 0; }\n','cpp')
# lifetimes of the parameter's bound facts of pointers to rows, through a typedef of the header
w('row_td','typedef int row[];\nvoid put(row *p, int n) CERASTES_REQUIRES(p != nullptr);\n','void put(int (*p)[5], int n) { }\n','int main(void) { return 0; }\n')
w('row_st','static const int K = 2;\nvoid put(int (*p)[K]) CERASTES_REQUIRES(p != nullptr);\n','void put(int (*p)[2]) { }\n','int main(void) { return 0; }\n')
