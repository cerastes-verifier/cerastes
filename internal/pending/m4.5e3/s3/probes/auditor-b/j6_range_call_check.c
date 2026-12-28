#include "h.h"
void scramble(struct P *q, int m) CERASTES_REQUIRES(cerastes_owns_range(q, m) && 0 <= m) CERASTES_ENSURES(cerastes_owns_range(q, m));
void g(struct P *p, int n) CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ CERASTES_CHECK(cerastes_forall(x_nonneg, p, n));
  scramble(p + 1, 1);
  CERASTES_CHECK(cerastes_forall(x_nonneg, p, n)); }
