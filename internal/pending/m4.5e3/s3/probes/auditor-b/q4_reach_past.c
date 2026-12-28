#include "h.h"
CERASTES_PURE bool f1(int k, const struct I *p, int m) { return !(0 <= k && k < m) || (k < 2 && p[k].used) || p[k].v <= 2147483647; }
void g(struct I *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ CERASTES_CHECK(cerastes_forall(f1, p, 3)); }
