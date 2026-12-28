#include "h.h"
void g(struct P *p, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n) && p[0].x == 1) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && !cerastes_forall(x_zero, p, n + 1))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
