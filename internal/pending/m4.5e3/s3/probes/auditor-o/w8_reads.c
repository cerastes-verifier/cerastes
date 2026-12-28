#include "common.h"
CERASTES_PURE bool eq0(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(q[k].x);
}
// q lent read-only and equal to nothing; claims q's x at entry where the loop copies q's y
void bad(struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_reads_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_reads_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(eq0, p, q, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = q[i].y; i = i + 1; }
}
void good(struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_reads_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_reads_range(q, n) && cerastes_forall(eq0, p, q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_x, q, n) && cerastes_forall(eq0, p, q, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = q[i].x; i = i + 1; }
}
