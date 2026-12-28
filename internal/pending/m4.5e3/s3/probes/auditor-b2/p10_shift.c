#include "h.h"
struct P ga[2];
CERASTES_PURE bool next_zero(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k + 1].x == 0; }
int g(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(r, cerastes_owns(ga) && r == 0)
{ int i = 0; ga[0].x = 0; ga[1].x = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(next_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
