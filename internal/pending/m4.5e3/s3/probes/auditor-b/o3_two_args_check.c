#include "h.h"
CERASTES_PURE bool le2(int k, const struct P *p, const struct P *q, int m) { return !(0 <= k && k < m) || p[k].x <= q[k].y; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P a[3] = {{0, 0}, {0, 0}, {0, 0}};
  struct P b[3];
  b[0].y = 0; b[1].y = 0; b[2].x = 0;
  CERASTES_CHECK(cerastes_forall(le2, a, b, 3));
  return a[0].x; }
