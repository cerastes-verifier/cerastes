#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ const struct P v[2];
  CERASTES_CHECK(cerastes_forall(x_small, v, 2));
  return 0; }
