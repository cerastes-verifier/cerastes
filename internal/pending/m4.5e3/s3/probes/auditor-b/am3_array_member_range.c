#include "h.h"
struct AM { int a[2]; int x; int b[3]; int y; };
CERASTES_PURE bool xy(int k, const struct AM *p, int m) { return !(0 <= k && k < m) || p[k].x <= p[k].y; }
void g(struct AM *p, int n) CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(xy, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(xy, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(xy, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].b[0] = 5; if (p[i].y > -5) { p[i].y = p[i].y - 1; } i = i + 1; } }
