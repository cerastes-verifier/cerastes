import os
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p8')
def w(n,h,a,b,e='c'):
    os.makedirs(f'{P}/{n}',exist_ok=True)
    for f,t in (('h.h','#include <cerastes.h>\n'+h),('a.'+e,'#include "h.h"\n'+a),('b.'+e,'#include "h.h"\n'+b)): open(f'{P}/{n}/{f}','w').write(t)
I='#include <stdlib.h>\n'
SW='int k = 0; switch (%s) { case A: k = 1; break; case B: k = 2; break; } CERASTES_CHECK(k != 0); if (k == 0) { exit(3); }'
EA='enum e { A = 0, B = 1 };\n'; EB='enum e { X = 0, Y = 1, Z = 7 };\n'
rc=' CERASTES_REQUIRES(cerastes_owns(o->f)) CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)'
M='int main(void) { return 0; }\n'; MX='int main() { return 0; }\n'
w('ec_row','extern "C" void put(int (*p)[]);\n','extern "C" void put(int (*p)[5]) { }\n',MX,'cpp')
w('x_rowv','extern int (*rows)[];\nint use(int k);\n','int (*rows)[5] = nullptr;\nint use(int k) { return k; }\n',MX,'cpp')
w('x_row','void put(int (*p)[]) CERASTES_REQUIRES(1 > 0);\n','void put(int (*p)[5]) { }\n',MX,'cpp')
w('x_unenum','enum e : int;\nvoid take(e v) CERASTES_REQUIRES(true);\n',I+'enum e : int { A = 0, B = 1 };\nvoid take(e v) { '+SW%'v'+' }\n','enum e : int { Z = 7 };\nint main() { take(Z); return 0; }\n','cpp')
# two header declarations, nested and in one file
def many(n,files,a):
    d=f'{P}/{n}'; os.makedirs(d,exist_ok=True)
    for f,t in files.items(): open(f'{d}/{f}','w').write(t)
    open(d+'/a.c','w').write(a)
C='#include <cerastes.h>\n'
many('two',{'h1.h':C+'void take(unsigned v);\n','h2.h':C+EA+'void take(enum e v);\n'},'#include "h1.h"\n#include "h2.h"\n'+M)
many('nst',{'h1.h':C+'#include "h2.h"\nvoid take(unsigned v);\n','h2.h':C+EA+'void take(enum e v);\n'},'#include <cerastes.h>\n\n#include "h1.h"\n'+M)
many('same',{'h1.h':C+EA+'void take(unsigned v);\nvoid take(enum e v);\n'},'#include "h1.h"\n'+M)
many('var2',{'h1.h':C+'extern unsigned g;\n','h2.h':C+EA+'extern enum e g;\n'},'#include "h1.h"\n#include "h2.h"\n'+M)
many('third',{'h1.h':C+'void take(unsigned v);\n','h2.h':C+'void take(unsigned v);\n'},'#include "h1.h"\n#include "h2.h"\n'+EA+'void take(enum e v) { }\n')
many('split',{'h1.h':C+'void take(unsigned v);\n','h2.h':C+EA+'void take(enum e v);\n'},'#include "h1.h"\n#include \\\n "h2.h"\n'+M)
many('guard',{'h1.h':'#pragma once\n'+C+'void take(unsigned v);\n','h2.h':'#pragma once\n#include "h1.h"\nvoid take(unsigned v);\n'},'#include "h1.h"\n#include "h2.h"\nvoid take(unsigned v) { }\n')
many('stg',{'h1.h':C+'struct s;\nstatic void take(struct s v);\n'},'#include "h1.h"\nstruct s { int a; };\nstatic void take(struct s v) { }\nint use(void) { struct s v = {1}; take(v); return 0; }\n')
