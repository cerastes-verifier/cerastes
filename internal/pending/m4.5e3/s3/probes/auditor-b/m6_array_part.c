#include "h.h"
struct W { struct P v[2]; int z; };
void g(struct W *w, struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*w) && cerastes_reads_range(p, 0) && w->v[0].x >= 0 && w->v[1].x >= 0)
    CERASTES_ENSURES(cerastes_owns(*w))
{ p = w->v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_nonneg, p, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { w->v[i].x = -1; i = i + 1; } }
