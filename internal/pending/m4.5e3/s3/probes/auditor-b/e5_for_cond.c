#include "h.h"
void g(struct P *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  for (; i < n && p[i].x >= 0; i = i + 1) { if (p[i].y == 3) { p[i].x = -1; continue; } } }
