#include "h.h"
CERASTES_PURE bool taut(int k, const struct P *p, int m) { return !(0 <= k && k < m) || (p[k].x <= p[k + 1].y) == (p[k].x <= p[k + 1].y); }
int g(void) CERASTES_ENSURES(r, r == 1)
{ struct P v[3];
  v[0].x = 1; v[1].x = 1; v[2].x = 1; v[1].y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(taut, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return v[0].x; }
