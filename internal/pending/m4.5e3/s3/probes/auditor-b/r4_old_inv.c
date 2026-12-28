#include "h.h"
CERASTES_PURE bool same(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].x); }
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 7; i = i + 1; } }
