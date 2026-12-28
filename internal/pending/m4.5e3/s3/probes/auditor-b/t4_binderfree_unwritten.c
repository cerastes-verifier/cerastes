#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[2].y <= 2147483647 || p[k].x == 0; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[3];
  v[0].x = 0; v[1].x = 0; v[2].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(f1, v, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = 0; i = i + 1; }
  return v[0].x; }
