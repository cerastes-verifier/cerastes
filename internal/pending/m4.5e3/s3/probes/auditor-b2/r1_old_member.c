#include "h.h"
CERASTES_PURE bool same_old(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].x); }
int g(struct P *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0].x == 0 && p[1].x == 0) CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(same_old, p, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { p[i].x = 1; i = i + 1; }
  return 0; }
