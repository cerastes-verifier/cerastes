#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct one { const int x; int y; };
struct buf { int *data CERASTES_OWNING; long n; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void f(struct one *q, const int *w)
    CERASTES_REQUIRES(cerastes_reads(*q) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(cerastes_reads(*q) && cerastes_reads_range(w, 2))
{
  struct one *c = q;
  struct buf *z CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (z == NULL) { return; }
  z->n = 1;
  struct buf **pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT((*pz)->n == 0 || (cerastes_owns(*c) && cerastes_forall(nn, w, 2)))
  CERASTES_INVARIANT(cerastes_owns_block(z))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  free((*pz)->data);
  free(z);
}
int main(void) { return 0; }
