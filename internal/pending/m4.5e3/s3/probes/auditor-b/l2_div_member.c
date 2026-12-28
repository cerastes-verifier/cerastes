#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || 100 / p[k].y >= 0 || p[k].x == 0; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[2] = {{0, 1}, {0, 0}};
  CERASTES_CHECK(cerastes_forall(f1, v, 2));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(f1, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
