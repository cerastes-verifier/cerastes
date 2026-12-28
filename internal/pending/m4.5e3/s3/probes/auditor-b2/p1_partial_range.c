#include "h.h"
struct P ga[2];
int g(void) CERASTES_REQUIRES(cerastes_owns_range(ga, 1) && ga[0].x == 0) CERASTES_ENSURES(r, cerastes_owns_range(ga, 1) && r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
