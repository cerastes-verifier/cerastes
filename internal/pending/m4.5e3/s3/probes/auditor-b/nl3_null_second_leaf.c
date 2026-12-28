#include "h.h"
CERASTES_PURE bool two(int k, const struct P *p, int m) { return !(0 <= k && k < m) || (p[k].x <= 2147483647 && (k != 0 || p[k].y <= 2147483647)); }
void g(struct P *p, int c) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ struct P *q = p;
  if (c) { q = NULL; }
  CERASTES_CHECK(cerastes_forall(two, q, 2)); }
