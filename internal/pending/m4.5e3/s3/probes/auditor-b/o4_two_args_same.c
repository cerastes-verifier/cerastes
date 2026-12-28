#include "h.h"
CERASTES_PURE bool le2(int k, const struct P *p, const struct P *q, int m) { return !(0 <= k && k < m) || p[k].x <= q[k].y; }
void g(struct P *p, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(le2, p, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(le2, p, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(le2, p, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i].x < 2147483647) { p[i].y = p[i].x; p[i].x = p[i].x + 1; } i = i + 1; } }
