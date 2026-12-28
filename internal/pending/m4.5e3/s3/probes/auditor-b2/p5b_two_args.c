#include "h.h"
struct P ga[2];
struct P gb[2];
CERASTES_PURE bool same_x(int k, const struct P *p, const struct P *q, int m) { return !(0 <= k && k < m) || p[k].x == q[k].x; }
int g(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(r, cerastes_owns(ga) && r == 0)
{ int i = 0; ga[0].x = 0; ga[1].x = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(same_x, ga, gb, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return ga[0].x; }
