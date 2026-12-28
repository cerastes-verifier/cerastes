#include "common.h"
// two ranges on one block, second parameter named by the site and equal to p + m
CERASTES_PURE bool kept_from(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}
// right: q == p + m, keeps y of q's part while writing y of p's part
void ok(struct P *p, struct P *q, int m, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && cerastes_owns_range(q, n) && 1 <= m && 1 <= n && q == p + m)
    CERASTES_ENSURES(cerastes_owns_range(p, m) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(kept_y, q, n))
  CERASTES_DECREASES(m - i)
  while (i < m) { p[i].y = 0; i = i + 1; }
}
// wrong: writes q's part through p's index past m
void bad(struct P *p, struct P *q, int m, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && cerastes_owns_range(q, n) && 1 <= m && 1 <= n && q == p + m)
    CERASTES_ENSURES(cerastes_owns_range(p, m) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(kept_y, q, n))
  CERASTES_DECREASES(m - i)
  while (i < m) { p[i].y = 0; q[0].y = 1; i = i + 1; }
}
