#include "common.h"
struct Q { int x; int y; };
CERASTES_PURE bool cross(int k, const struct P *p, const struct Q *q, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(q[k].y);
}
void f(struct P *p, struct Q *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(cross, p, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
