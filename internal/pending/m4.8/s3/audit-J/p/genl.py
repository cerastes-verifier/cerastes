import sys
P=sys.argv[1]
src=open(P+'/z2.c').read()
progs={}
progs['z2a']=src.replace(' two(&s.b[0], &s.b[1]);','')
progs['z2b']=src.replace(' s.a[i] = i;','')
progs['z2c']=src.replace('poke(&a);','')
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
'''
def G(inv):
    return H+f'''int main(void)
{{
  int w[3] = {{1, 2, 3}};
  const int *p = NULL;
  const int *q = NULL;
  {{
    struct S s = {{{{1, 2, 3}}, {{4, 5, 6}}}};
    p = s.b;
    q = s.a;
    w[1] = s.a[0];
  }}
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && w[1] == 1)
  CERASTES_INVARIANT({inv})
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
  return w[0] * 0;
}}
'''
progs['e1']=G('!(p < q) || cerastes_forall(nn, w, 3)')
progs['e2']=G('!(p < q) || w[0] == 1')
progs['e3']=G('!(p < q) || w[0] == 7')   # C order: p after q, so !(p<q) true
progs['e4']=G('!(q < p) || w[0] == 7')   # q before p: C's order holds, so the clause is false
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(progs))
