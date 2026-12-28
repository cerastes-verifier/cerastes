#include "h.h"
void scramble(struct P *q, int m) CERASTES_REQUIRES(cerastes_owns_range(q, m) && 0 <= m) CERASTES_ENSURES(cerastes_owns_range(q, m));
void g(struct P *p, int n) CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 0) { scramble(p + 1, 1); } i = i + 1; } }
