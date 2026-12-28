#include "h.h"
CERASTES_PURE bool taut(int k, const struct P *p, int m) { return !(0 <= k && k < m) || (p[k].x <= p[k + 1].y) == (p[k].x <= p[k + 1].y); }
void g(struct P *p, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ CERASTES_CHECK(cerastes_forall(taut, p, n)); }
