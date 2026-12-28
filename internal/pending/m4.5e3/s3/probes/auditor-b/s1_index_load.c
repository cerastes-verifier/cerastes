#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || !(0 <= p[k].y && p[k].y < m) || p[p[k].y].x >= 0; }
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(f1, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f1, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
