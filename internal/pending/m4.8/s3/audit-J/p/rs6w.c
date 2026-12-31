#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct one { const int x; int y; };
struct pl { long n; int m; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void f(struct pl **pz, struct one *q, const int *w)
    CERASTES_REQUIRES(cerastes_owns(*pz) && cerastes_owns_block(*pz) && cerastes_reads(*q) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0 && (*pz)->n == 1)
    CERASTES_ENSURES(cerastes_owns(*pz) && cerastes_owns_block(*pz) && cerastes_reads(*q) && cerastes_reads_range(w, 2))
{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_forall(nn, w, 2) && ((*pz)->n == 0 || (cerastes_owns(*c) && cerastes_forall(nn, w, 1))))
  CERASTES_INVARIANT(cerastes_owns_block(*pz))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
}
int main(void) { return 0; }
