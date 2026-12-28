#include "common.h"
void offs(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(true)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p + 1, n - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
