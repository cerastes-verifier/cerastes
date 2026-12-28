#include "h.h"
CERASTES_PURE bool le2(int k, const struct P *p, const struct P *q, int m) { return !(0 <= k && k < m) || p[k].x <= q[k].y; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P a[3] = {{0, 0}, {0, 0}, {0, 0}};
  struct P b[2] = {{0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(le2, a, b, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return a[0].x + b[0].x; }
