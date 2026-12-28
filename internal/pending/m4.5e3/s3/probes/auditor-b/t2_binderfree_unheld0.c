#include "h.h"
CERASTES_PURE bool y_nonpos(int k, const struct P *p, int m) { return !(1 <= k && k < m) || p[k].y <= 0; }
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(1 <= k && k < m) || p[0].x >= p[k].y; }
void g(struct P *p, int n) CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p + 1, n - 1) && cerastes_forall(y_nonpos, p, n)) CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(y_nonpos, p, n) && cerastes_forall(f1, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
