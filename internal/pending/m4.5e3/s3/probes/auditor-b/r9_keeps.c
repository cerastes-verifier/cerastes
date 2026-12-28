#include "h.h"
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_KEEPS(cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = -1; i = i + 1; } }
