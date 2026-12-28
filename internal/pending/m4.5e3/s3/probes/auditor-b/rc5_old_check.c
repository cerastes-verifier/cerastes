#include "h.h"
CERASTES_PURE bool same(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].x); }
void g(struct P *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ p[0].x = 7; CERASTES_CHECK(cerastes_forall(same, p, 2)); }
