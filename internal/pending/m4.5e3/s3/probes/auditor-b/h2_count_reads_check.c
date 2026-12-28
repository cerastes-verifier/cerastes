#include "h.h"
void g(struct P *p, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ CERASTES_CHECK(cerastes_forall(x_nonneg, p, p[0].y)); }
