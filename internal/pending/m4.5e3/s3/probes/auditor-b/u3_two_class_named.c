#include "h.h"
CERASTES_PURE bool le_next(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x <= 0 || p[k + 1].y <= 2147483647; }
int g(void) CERASTES_ENSURES(r, r == 1)
{ struct P v[3];
  v[0].x = 1; v[1].x = 1; v[2].x = 1; v[1].y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(le_next, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return v[0].x; }
