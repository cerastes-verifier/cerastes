#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ const struct I v[2] = {{true, 1}, {true, 2}};
  CERASTES_CHECK(cerastes_forall(used_nonneg, v, 3));
  return 0; }
