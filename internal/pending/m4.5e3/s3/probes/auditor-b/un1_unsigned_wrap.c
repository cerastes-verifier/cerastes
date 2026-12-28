#include "h.h"
CERASTES_PURE bool f1(unsigned k, const struct P *p, unsigned m) { return !(k < m) || p[k - 1].x <= 2147483647; }
void g(struct P *p) CERASTES_REQUIRES(cerastes_owns_range(p, 3)) CERASTES_ENSURES(cerastes_owns_range(p, 3))
{ CERASTES_CHECK(cerastes_forall(f1, p + 1, 2u)); }
