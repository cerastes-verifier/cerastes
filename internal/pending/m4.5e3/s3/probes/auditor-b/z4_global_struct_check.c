#include "h.h"
struct P gs;
int g(void) CERASTES_REQUIRES(cerastes_owns(gs)) CERASTES_ENSURES(r, cerastes_owns(gs) && r == -1)
{ gs.x = -1;
  CERASTES_CHECK(cerastes_forall(x_nonneg, &gs, 2));
  return gs.x; }
