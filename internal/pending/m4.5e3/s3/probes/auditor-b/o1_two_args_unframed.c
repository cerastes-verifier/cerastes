#include "h.h"
CERASTES_PURE bool le2(int k, const struct P *p, const struct P *q, int m) { return !(0 <= k && k < m) || p[k].x <= q[k].y; }
CERASTES_PURE bool y_zero(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].y == 0; }
void g(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_owns_range(q, n - 1) && cerastes_forall(x_zero, p, n) && cerastes_forall(y_zero, q, n - 1))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n - 1))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_zero, p, n) && cerastes_forall(y_zero, q, n - 1) && cerastes_forall(le2, p, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
