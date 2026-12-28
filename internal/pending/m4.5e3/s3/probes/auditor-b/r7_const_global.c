#include "h.h"
const struct P cg[2] = {{1, 1}, {2, 2}};
void g(void) CERASTES_REQUIRES(true)
{ CERASTES_CHECK(cerastes_forall(x_nonneg, cg, 2)); }
