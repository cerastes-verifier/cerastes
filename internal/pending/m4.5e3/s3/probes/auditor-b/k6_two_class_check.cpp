#include "h.h"
CERASTES_PURE bool taut(int k, const struct P *p, int m) { return !(0 <= k && k < m) || (p[k].x <= p[k + 1].y) == (p[k].x <= p[k + 1].y); }
int g(void) CERASTES_ENSURES(r, r == 1)
{ struct P v[3];
  v[0].x = 1; v[1].x = 1; v[2].x = 1; v[1].y = 0;
  CERASTES_CHECK(cerastes_forall(taut, v, 2));
  return v[0].x; }
