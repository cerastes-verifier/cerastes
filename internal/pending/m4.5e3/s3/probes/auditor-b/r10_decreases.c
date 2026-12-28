#include "h.h"
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(cerastes_forall(x_nonneg, p, n) ? n - i : n - i)
  while (i < n) { i = i + 1; } }
