import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct one { const int x; int y; };
struct pl { long n; int m; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
'''
def G(inv,claim='cerastes_reads(*q)'):
    return H+f'''void f(struct pl **pz, struct one *q, const int *w)
    CERASTES_REQUIRES(cerastes_owns(*pz) && cerastes_owns_block(*pz) && {claim} && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0 && (*pz)->n == 1)
    CERASTES_ENSURES(cerastes_owns(*pz) && cerastes_owns_block(*pz) && {claim} && cerastes_reads_range(w, 2))
{{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
{inv}  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
}}
int main(void) {{ return 0; }}
'''
progs={}
Z='  CERASTES_INVARIANT(cerastes_owns_block(*pz))\n'
R='(*pz)->n == 0'
A1=f'  CERASTES_INVARIANT({R} || (cerastes_forall(nn, w, 2) && cerastes_owns(*c)))\n'
A2=f'  CERASTES_INVARIANT({R} ? cerastes_forall(nn, w, 2) : cerastes_owns(*c))\n'
A3=f'  CERASTES_INVARIANT({R} || cerastes_owns(*c))\n'
A4=f'  CERASTES_INVARIANT(cerastes_forall(nn, w, 2) && ({R} || (cerastes_owns(*c) && cerastes_forall(nn, w, 1))))\n'
progs['rs1w']=G(A1+Z); progs['rs2w']=G(A2+Z); progs['rs3w']=G(Z+A1); progs['rs4w']=G(Z+A2); progs['rs5w']=G(Z+A3); progs['rs6w']=G(A4+Z)
progs['rs7']=G(Z+A3,'cerastes_owns(*q)')
for n,x in progs.items(): open(f'{P}/{n}.c','w').write(x)
print(' '.join(progs))
