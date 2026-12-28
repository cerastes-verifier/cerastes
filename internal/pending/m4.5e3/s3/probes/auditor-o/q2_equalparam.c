#include "common.h"
void f(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && q == p && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
