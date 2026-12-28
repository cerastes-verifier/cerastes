#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m, int j) { return !(0 <= k && k < m) || p[k + j].x >= 0; }
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n < 100) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f1, p, n, 1))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
