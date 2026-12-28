#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[1].x <= 2147483647; }
CERASTES_PURE bool f2(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[5].y <= 2147483647; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[2];
  v[0].x = 0; v[0].y = 0; v[1].y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(f1, v, 2) && cerastes_forall(f2, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return v[0].x; }
