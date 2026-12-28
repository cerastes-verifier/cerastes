#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[1].x >= k; }
void g(struct P *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ p[1].x = 5; CERASTES_CHECK(cerastes_forall(f1, p, 2)); }
