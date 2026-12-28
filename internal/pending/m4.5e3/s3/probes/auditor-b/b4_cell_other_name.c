#include "h.h"
void f(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && q == p && cerastes_owns(*q) && cerastes_owns_range(p + 1, n - 1) && cerastes_forall(x_zero, p, n))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns_range(p + 1, n - 1) && cerastes_forall(x_zero, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_zero, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q->x = 5;
    i = i + 1;
  }
}
