#include "h.h"
struct P gs;
int g(void) CERASTES_REQUIRES(cerastes_owns(gs) && gs.x >= 0) CERASTES_ENSURES(r, cerastes_owns(gs) && r == -1)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_nonneg, &gs, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { gs.x = -1; i = i + 1; }
  return gs.x; }
