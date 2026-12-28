#include "h.h"
struct BF { int x : 3; int y; };
CERASTES_PURE bool f1(int k, const struct BF *p, int m) { return !(0 <= k && k < m) || p[k].x >= -4; }
void g(struct BF *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ CERASTES_CHECK(cerastes_forall(f1, p, 2)); }
