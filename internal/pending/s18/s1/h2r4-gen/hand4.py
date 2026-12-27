import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p4')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
V='#include <stdarg.h>\n'
M='int main(void) { return 0; }\n'
w('va1',V+'void vlog(const char *f, va_list ap);\n','void vlog(const char *f, va_list ap) { }\n',M)
w('va2',V+'void vlog(const char *f, va_list ap);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('va3','#include <stdio.h>\n'+V+'struct logger { void (*sink)(const char *f, va_list ap); int level; };\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('va4',V+'typedef void sink(const char *f, va_list ap);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('va5',V+'void vlog(const char *f, va_list ap) CERASTES_REQUIRES(f != nullptr);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('va6','#include <cstdarg>\nvoid vlog(const char *f, va_list ap);\nstruct l { void (*sink)(const char *f, std::va_list ap); };\nint use(int k);\n','int use(int k) { return k; }\n','int main() { return 0; }\n','cpp')
w('va7',V+'struct st { va_list ap; int k; };\nvoid run(struct st *s);\nstruct st mk(void);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('va8',V+'void vlog(const char *f, __builtin_va_list ap);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('va9',V+'void vlog(const char *f, va_list *ap);\nva_list *get(void);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('sk1','#define _GNU_SOURCE 1\n#include <sys/socket.h>\nint bindx(int f, const struct sockaddr *a, socklen_t l);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('bu1','int use(int k);\nint __builtin_abs(int);\n','int use(int k) { return k; }\n',M)
w('bi128','__int128 f(__int128 v);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('dbl','double f(double v);\nlong double g(long double v);\nfloat _Complex h(float _Complex v);\n_Float128 q(_Float128 v);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('atom','#include <stdatomic.h>\nextern atomic_int n;\nvoid f(atomic_int *p);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('thr','extern _Thread_local int n;\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('uni','union u { int a; unsigned char b[4]; };\nvoid f(union u v);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('bitf','struct fl { unsigned a : 1; unsigned b : 3; };\nvoid f(struct fl v);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('vec','typedef int v4 __attribute__((vector_size(16)));\nv4 f(v4 a);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('stdf','#include <stdio.h>\nvoid dump(FILE *f, int k);\nint use(int k);\n','void dump(FILE *f, int k) { }\nint use(int k) { return k; }\n',M)
w('tmv','#include <time.h>\nvoid show(struct tm t);\nstruct tm mk(void);\nint use(int k);\n','int use(int k) { return k; }\n',M)
w('divv','#include <stdlib.h>\ndiv_t dv(int a, int b);\nint use(int k);\n','int use(int k) { return k; }\n',M)
