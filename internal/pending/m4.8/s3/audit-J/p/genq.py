import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
struct one { const int x; int y; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
'''
LOOP3='''  CERASTES_INVARIANT(0 <= i && i <= 3)
%s  CERASTES_DECREASES(3 - i)
'''
def L(*inv): return LOOP3 % ''.join('  CERASTES_INVARIANT(%s)\n'%x for x in inv)
BODY='''int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  int *x = s.a;
  int *y = s.b;
  int i = 0;
%s  while (i < 3) { i++; }
%s  return w[0] * 0 + s.a[0] * 0 + s.b[0] * 0;
}
'''
progs={}
progs['q1']=H+BODY%(L('cerastes_forall(nn, w, x < y ? 2 : 0) || i < 0'),'')
progs['q2']=H+BODY%(L('i < 0 || cerastes_forall(nn, w, !(y < x) ? 2 : 0)'),'  CERASTES_CHECK(i > 5 || cerastes_forall(nn, w, x < y ? 2 : 0));\n')
progs['q3']=H+BODY%(L('!(x < y) || cerastes_forall(nn, w, 2)'),'  CERASTES_CHECK(x < y);\n')
progs['q4']=H+BODY%(L('!(x < y) ? cerastes_forall(ng, w, 2) : cerastes_forall(nn, w, 2)'),'  CERASTES_CHECK(x < y ? cerastes_forall(nn, w, 2) : i == 77);\n')
progs['q5']=H+BODY%(L('cerastes_forall(nn, w, 2) || y < x'),'  CERASTES_CHECK(cerastes_forall(nn, w, 2) || y < x);\n')
# through a call, both classes; the call's argument holds the ordering
G='''int g(const int *x, const int *y, const int *w)
    CERASTES_REQUIRES(cerastes_live(*x) && cerastes_live(*y) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0)
    CERASTES_REQUIRES(cerastes_forall(nn, w, x < y ? 2 : 0) || !(x < y))
    CERASTES_ENSURES(r, cerastes_live(*x) && cerastes_live(*y) && cerastes_reads_range(w, 2))
    CERASTES_ENSURES(r, r == ((x < y) ? 1 : 0))
{
  return x < y;
}
'''
progs['q6']=H+G.replace('return x < y;','return x < y;')+'''int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  int t = g(s.a, s.b, w);
  CERASTES_CHECK(t == 1 || t == 0);
  return w[0] * 0;
}
'''
progs['q7']=H+'''int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  int *x = s.a;
  int *y = s.b;
  int i = 0;
'''+L('t0 == 2 || x < y'.replace('t0 == 2','cnt(w, x < y ? 2 : 0) == 2'))+'''  while (i < 3) { i++; }
  CERASTES_CHECK(cnt(w, x < y ? 2 : 0) == 2);
  return w[0] * 0 + s.a[0] * 0 + s.b[0] * 0;
}
'''
# written atom with an ordering guard over const member; right and wrong
A='''void f(struct one *q, const int *w) CERASTES_REQUIRES(%s(*q) && cerastes_reads_range(w, 4)) CERASTES_ENSURES(%s(*q) && cerastes_reads_range(w, 4))
{
  const int *x = w + 1;
  const int *y = w + 2;
  struct one *c = q;
  int i = 0;
'''+L('w[0] >= w[0] && (%s || cerastes_owns(*c))')+'''  while (i < 3) { i++; }
}
int main(void) { return 0; }
'''
progs['q8']=H+A%('cerastes_owns','cerastes_owns','y < x')
progs['q9w']=H+A%('cerastes_reads','cerastes_reads','y < x')
progs['q10w']=H+A%('cerastes_reads','cerastes_reads','!(x < y)')
progs['q11']=H+A%('cerastes_reads','cerastes_reads','x < y')
B='''void f(struct S *s, struct one *q) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*q))
{
  const int *x = s->a;
  const int *y = s->b;
  struct one *c = q;
  int i = 0;
'''+L('%s || cerastes_owns(*c)')+'''  while (i < 3) { i++; }
}
int main(void) { return 0; }
'''
# members: S(x<y) false, so the atom is claimed: wrong
progs['q12w']=H+B%'x < y'
progs['q13']=H+B%'!(y < x)'
progs['q14w']=H+B%'!(x < y)'
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
