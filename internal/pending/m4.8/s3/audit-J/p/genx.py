import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <cstddef>
#include <cstdlib>
struct S { int a; int b; };
struct K { const int x; int y; };
struct A { int a[3]; int b[3]; };
void inc(int& p) CERASTES_REQUIRES(cerastes_owns(p)) CERASTES_ENSURES(cerastes_owns(p)) { p = 9; }
void poke(K& p) CERASTES_REQUIRES(cerastes_owns(p)) CERASTES_ENSURES(cerastes_owns(p)) { p.y = 9; }
void look(const int& p) CERASTES_REQUIRES(cerastes_reads(p)) CERASTES_ENSURES(cerastes_reads(p));
void eat(const int& p) CERASTES_REQUIRES(cerastes_reads(p));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
'''
LOOP3='''  CERASTES_INVARIANT(0 <= i && i <= 3)
%s  CERASTES_DECREASES(3 - i)
'''
def L(*inv): return LOOP3 % ''.join('  CERASTES_INVARIANT(%s)\n'%x for x in inv)
def F(pre,inv,body='',post='',params=None,spec=''):
    head=f'void f({params}) {spec}' if params else 'int main()'
    tail='}\nint main() { return 0; }\n' if params else '  return 0;\n}\n'
    return H+f'''{head}
{{
{pre}  int i = 0;
{L(*inv)}  while (i < 3) {{ {body} i++; }}
{post}{tail}'''
progs={}
SS='  S s = {1, 2};\n  S t = {3, 4};\n'
progs['cx1w']=F(SS+'  S& r = s;\n',[],'r.a = i;','  CERASTES_CHECK(s.b == 2 && t.a == 3);\n  CERASTES_CHECK(s.a == 1); // wrong\n')
progs['cx2w']=F(SS+'  int& r = s.a;\n',[],'r = i;','  CERASTES_CHECK(s.a == 1); // wrong\n')
progs['cx3w']=F(SS,[],'inc(s.a);','  CERASTES_CHECK(s.b == 2 && t.a == 3 && t.b == 4);\n  CERASTES_CHECK(s.a == 1); // wrong\n')
progs['cx4w']=F(SS+'  int c = 0;\n',[],'inc(c ? s.a : t.a);','  CERASTES_CHECK(t.a == 3); // wrong\n')
progs['cx5w']=F(SS+'  S& r = t;\n',[],'inc(r.a); (i > 5 ? s : r).b = 7;','  CERASTES_CHECK(t.b == 4); // wrong\n')
progs['cx6w']=F('  K a = {1, 2};\n  K b = {3, 4};\n  K& r = a;\n',[],'poke(r);','  CERASTES_CHECK(b.x == 3);\n  CERASTES_CHECK(a.y == 2); // wrong\n')
progs['cx7w']=F('',['cerastes_owns(q)'],'eat(q.x);','',params='K& q',spec='CERASTES_REQUIRES(cerastes_owns(q)) CERASTES_ENSURES(cerastes_owns(q))')
progs['cx8w']=F('  K* c = &q;\n',['*w == 0 || cerastes_owns(*c)'],'','',params='K& q, const int* w',spec='CERASTES_REQUIRES(cerastes_reads(q) && cerastes_reads(*w) && *w == 1) CERASTES_ENSURES(cerastes_reads(q) && cerastes_reads(*w))')
progs['cx9w']=F('  A s = {{1, 2, 3}, {4, 5, 6}};\n  A& r = s;\n  int w[2] = {1, 2};\n',['r.a < r.b || cerastes_forall(nn, w, 0 + 2)'],'w[0] = -1;','')
progs['cx10w']=F('  S v[3] = {{1, 2}, {3, 4}, {5, 6}};\n  S& r = v[0];\n  int k = 1;\n',['1 <= k && k <= 4 && k == i + 1'],'if (k < 3) { v[k].a = 5; } r.a = 7; k = k + 1;','  CERASTES_CHECK(v[0].a == 1); // wrong\n')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t); open(f'{P}/{n}.cpp','w').write(t)
import os
for n in progs: os.remove(f'{P}/{n}.c')
print(' '.join(f'{P}/{n}.cpp' for n in progs))
