#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k + 1 < m) || p[k].x == p[k + 1].x; }
struct W { struct P v[2]; int z; };
void g(struct W *w, struct P *p) CERASTES_REQUIRES(cerastes_owns(*w) && cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns(*w) && cerastes_owns_range(p, 2))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, w->v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; } }
