#include "h.h"
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      p[i].x = -1;
      i = i + 1;
      continue;
    }
    i = i + 1;
  }
}
