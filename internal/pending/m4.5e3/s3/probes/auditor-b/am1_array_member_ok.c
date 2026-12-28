#include "h.h"
struct AM { int a[2]; int x; int b[3]; int y; };
CERASTES_PURE bool xy(int k, const struct AM *p, int m) { return !(0 <= k && k < m) || p[k].x <= p[k].y; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct AM v[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(xy, v, i))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { v[i].x = i; v[i].y = i + 1; v[i].a[1] = 9; i = i + 1; }
  CERASTES_CHECK(cerastes_forall(xy, v, 2));
  return v[0].x; }
