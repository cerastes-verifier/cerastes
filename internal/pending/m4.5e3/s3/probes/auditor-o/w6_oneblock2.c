#include "common.h"
void good(struct P *p, struct P *q, int m, int n)
    CERASTES_REQUIRES(1 <= m && m < 100 && 1 <= n && n < 100 && cerastes_owns_range(p, m) && cerastes_owns_range(q, n) && q == p + m)
    CERASTES_ENSURES(cerastes_owns_range(p, m) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(kept_y, p, m + n))
  CERASTES_DECREASES(m - i)
  while (i < m) { p[i].x = 0; q[0].x = 1; i = i + 1; }
}
void bad(struct P *p, struct P *q, int m, int n)
    CERASTES_REQUIRES(1 <= m && m < 100 && 1 <= n && n < 100 && cerastes_owns_range(p, m) && cerastes_owns_range(q, n) && q == p + m)
    CERASTES_ENSURES(cerastes_owns_range(p, m) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(kept_y, p, m + n))
  CERASTES_DECREASES(m - i)
  while (i < m) { q[0].y = 1; i = i + 1; }
}
