#include "common.h"
void bad(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(true)
{
  p[0].y = 1;
  {
    struct P *p = q;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
    CERASTES_DECREASES(n - i)
    while (i < n) { p[i].x = 0; i = i + 1; }
  }
}
