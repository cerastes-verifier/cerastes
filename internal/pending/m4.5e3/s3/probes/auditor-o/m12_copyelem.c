#include "common.h"
void bad(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i] = p[0]; i = i + 1; }
}
