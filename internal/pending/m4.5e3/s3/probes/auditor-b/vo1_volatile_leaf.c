#include "h.h"
struct V { volatile int x; int y; };
CERASTES_PURE bool f1(int k, const struct V *p, int m) { return !(0 <= k && k < m) || p[k].x == p[k].x; }
void g(struct V *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ CERASTES_CHECK(cerastes_forall(f1, p, 2)); }
