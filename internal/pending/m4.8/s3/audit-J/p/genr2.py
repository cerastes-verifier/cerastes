import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct one { const int x; int y; };
struct buf { int *data CERASTES_OWNING; long n; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
'''
def G(inv,extra='cerastes_owns_block(z)'):
    # z is a heap cell that a written atom carries; the guard of the atom on c reads *z
    return H+f'''void f(struct one *q, const int *w)
    CERASTES_REQUIRES(cerastes_reads(*q) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(cerastes_reads(*q) && cerastes_reads_range(w, 2))
{{
  struct one *c = q;
  struct buf *z = (struct buf *)calloc(1, sizeof(struct buf));
  if (z == NULL) {{ return; }}
  z->n = 1;
  struct buf **pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
{inv}  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
  free((*pz)->data);
  free(z);
}}
int main(void) {{ return 0; }}
'''
progs={}
Z='  CERASTES_INVARIANT(cerastes_owns_block(z))\n'
progs['rr1w']=G('  CERASTES_INVARIANT(z->n == 0 || (cerastes_forall(nn, w, 2) && cerastes_owns(*c)))\n'+Z)
progs['rr2w']=G('  CERASTES_INVARIANT(z->n == 0 ? cerastes_forall(nn, w, 2) : cerastes_owns(*c))\n'+Z)
progs['rr3w']=G(Z+'  CERASTES_INVARIANT(z->n == 0 || (cerastes_forall(nn, w, 2) && cerastes_owns(*c)))\n')
progs['rr4w']=G(Z+'  CERASTES_INVARIANT(cerastes_forall(nn, w, 2) && (z->n == 0 || cerastes_owns(*c)))\n')
progs['rr5w']=G(Z+'  CERASTES_INVARIANT(z->n == 0 || cerastes_owns(*c))\n')
progs['rr6w']=G('  CERASTES_INVARIANT((*pz)->n == 0 || (cerastes_owns(*c) && cerastes_forall(nn, w, 2)))\n'+Z)
for n,x in progs.items(): open(f'{P}/{n}.c','w').write(x.replace('struct buf *z = (struct buf *)','struct buf *z CERASTES_OWNING = (struct buf *)') if n=='rr6w' else x)
print(' '.join(progs))
