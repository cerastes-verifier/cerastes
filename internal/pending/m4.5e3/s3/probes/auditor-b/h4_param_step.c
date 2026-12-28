#include "h.h"
void g(struct P *p, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(true)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, 1))
  CERASTES_DECREASES(n - i)
  while (i < n) { p = p + 1; i = i + 1; } }
