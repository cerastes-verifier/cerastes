#include "h.h"
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n < 1000 && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n + 1 && cerastes_forall(x_nonneg, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 2;
    continue;
  }
}
