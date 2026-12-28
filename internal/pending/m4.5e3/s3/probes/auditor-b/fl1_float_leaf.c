#include "h.h"
struct F { double d; int x; };
CERASTES_PURE bool f1(int k, const struct F *p, int m) { return !(0 <= k && k < m) || p[k].d >= 0.0; }
void g(struct F *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ CERASTES_CHECK(cerastes_forall(f1, p, 2)); }
