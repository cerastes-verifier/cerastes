#include "h.h"
CERASTES_PURE bool x_five(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == 5; }
int g(const struct P *p) CERASTES_REQUIRES(p != NULL) CERASTES_ENSURES(r, r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_five, p, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
