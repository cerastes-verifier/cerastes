#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x - p[k + 1].x <= 0; }
void g(struct P *p, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f1, p, 0))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
