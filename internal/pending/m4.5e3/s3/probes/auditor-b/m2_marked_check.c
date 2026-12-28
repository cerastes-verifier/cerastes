#include "h.h"
void g(CERASTES_REF_TO_UNINIT struct P *p, int n) CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ CERASTES_CHECK(cerastes_forall(x_small, p, n)); }
