#include "h.h"
void put(int *d) CERASTES_REQUIRES(cerastes_owns(*d)) CERASTES_ENSURES(cerastes_owns(*d) && *d == -1) { *d = -1; }
void g(struct P *p, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { int *d = &p[i].x; put(d); i = i + 1; } }
