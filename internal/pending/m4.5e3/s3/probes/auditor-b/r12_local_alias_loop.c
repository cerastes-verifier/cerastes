#include "h.h"
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0; struct P *q = p;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
