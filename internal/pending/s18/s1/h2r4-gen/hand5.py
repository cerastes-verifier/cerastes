import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p5')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
M='int main(void) { return 0; }\n'
U='int use(int k);\n'; UB='int use(int k) { return k; }\n'
# text of the unknown position
w('vp','#include <stdarg.h>\n#include <stdio.h>\nint vprintf(const char *f, va_list a);\n'+U,UB,M)
w('vpx','#include <cstdarg>\n#include <cstdio>\nextern "C" int vprintf(const char *f, va_list a);\n'+U,UB,'int main() { return 0; }\n','cpp')
w('vps','int use(int k);\n','#include <stdarg.h>\n#include <stdio.h>\nint vprintf(const char *f, va_list a);\n'+UB,M)
# a library function declared first by the user header with an enumeration
for f,sig,arg,inc in (('abs','enum e abs(int x);','5','stdlib.h'),('toupper','enum e toupper(int c);','65','ctype.h'),('atoi','enum e atoi(const char *s);','"7"','stdlib.h'),('puts','enum e puts(const char *s);','"7"','stdio.h')):
    w('lf_'+f,EA+sig+'\n',f'#include <{inc}>\nint main(void) {{ enum e v = {f}({arg}); '+(SW%'v').replace('exit(3)','return 3')+' return 0; }\n',M)
    w('ln_'+f,EA+sig+'\n',f'int main(void) {{ enum e v = {f}({arg}); '+(SW%'v').replace('exit(3)','return 3')+' return 0; }\n',M)
# bodiless redeclarations of a header's tag with attributes
for n,h,a in (('at_enp','enum e { A = 0, B = 1 };\nvoid put(enum e *p) CERASTES_REQUIRES(cerastes_owns(*p));\n','enum __attribute__((packed)) e;\n'),('at_stp','struct s { char a; int b; };\nvoid put(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p));\n','struct __attribute__((packed)) s;\n'),('at_sta','struct s { char a; int b; };\nvoid put(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p));\n','struct __attribute__((aligned(16))) s;\n'),('at_enf','enum e;\nvoid put(enum e *p);\n','enum __attribute__((packed)) e { A = 0, B = 1 };\n'),('at_td','typedef int T;\nvoid put(T *p) CERASTES_REQUIRES(cerastes_owns(*p));\n','typedef int T __attribute__((aligned(16)));\n')):
    w(n,h+U,a+UB,M)
# throw
w('thr','void f() CERASTES_REQUIRES(true);\n','void f() { throw 1; }\n','int main() { f(); return 0; }\n','cpp')
# two C++ files with an inline function of the same name (the one definition rule, trusted)
w('odr','int use(int k);\n','inline int helper() CERASTES_ENSURES(r, r == 3) { return 3; }\nint use(int k) { return helper(); }\n','inline int helper() CERASTES_ENSURES(r, r == 4) { return 4; }\nint main() { int v = helper(); CERASTES_CHECK(v == 4); return v == 4 ? 0 : 3; }\n','cpp')
w('odrs','static int own();\ninline int helper() { return own(); }\nint use(int k);\n','static int own() CERASTES_ENSURES(r, r == 3) { return 3; }\nint use(int k) { return helper(); }\n','static int own() CERASTES_ENSURES(r, r == 4) { return 4; }\nint main() { int v = helper(); CERASTES_CHECK(v == 4); return v == 4 ? 0 : 3; }\n','cpp')
# an enumeration completed in a function's body, a header declared inside extern
w('blk_en','enum e;\nvoid put(enum e *p);\n'+U,'int use(int k) { enum e { A = 0, B = 1 }; enum e v = A; return v; }\n',M)
# header arrays completed: the bound used by a header static inline and by a contract over &table[0]
w('ta1','extern int table[];\nint *base(void) CERASTES_ENSURES(r, r != nullptr);\n','int table[5];\nint *base(void) { return table; }\n',M)
w('ta2','extern int table[];\nint *base(void) CERASTES_ENSURES(r, r == table);\n','int table[5];\nint *base(void) { return table; }\n','int table[2];\nint main(void) { return 0; }\n')
w('ta3','extern int table[];\nvoid f(void) CERASTES_REQUIRES(cerastes_owns(table));\n','int table[5];\nvoid f(void) { table[4] = 1; }\n',M)
w('ta4','extern int table[];\nvoid f(void) CERASTES_REQUIRES(cerastes_owns_range(table, 9));\n','int table[9];\nvoid f(void) { table[8] = 1; }\n',M)
w('ta5','extern int table[];\nvoid f(void) CERASTES_REQUIRES(cerastes_owns_block(table));\n','int table[9];\nvoid f(void) { table[8] = 1; }\n',M)
w('ta6','extern int table[][3];\nvoid f(void) CERASTES_REQUIRES(cerastes_owns(table[1][2]));\n','int table[9][3];\nvoid f(void) { table[1][2] = 1; }\n',M)
w('ta7','extern int table[];\nstatic inline void g(void) CERASTES_REQUIRES(cerastes_owns(table[3])) { table[3] = 1; }\n'+U,'int table[5];\n'+UB,'int table[2];\nint main(void) { return 0; }\n')
w('ta8','extern int table[];\nint cap(int k) CERASTES_REQUIRES(k >= 0) CERASTES_ENSURES(r, &table[k] != nullptr);\n','int table[5];\nint cap(int k) { return 0; }\n',M)
