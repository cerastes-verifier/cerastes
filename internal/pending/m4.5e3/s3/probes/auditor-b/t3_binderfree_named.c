#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[3].x <= 2147483647 || p[k].x == 0; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(f1, v, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].y = 1; i = i + 1; }
  return v[0].x; }
