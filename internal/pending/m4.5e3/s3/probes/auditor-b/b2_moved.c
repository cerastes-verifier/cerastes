#include "h.h"
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 1000 && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(true)
{
  int i = 0;
  p = p + 1;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
