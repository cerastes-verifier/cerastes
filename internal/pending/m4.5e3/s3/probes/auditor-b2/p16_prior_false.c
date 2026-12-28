#include "h.h"
struct P ga[2];
CERASTES_PURE bool x_five(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == 5; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_five, ga, 2) && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return i == 2 ? 0 : 1; }
