#include "h.h"
CERASTES_PURE bool f1(int k, const struct P *p, int m) { return !(0 <= k && k < m) || (*(p + k)).x >= 0; }
void g(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n < 100 && cerastes_forall(f1, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n + 1 && cerastes_forall(f1, p, i))
  CERASTES_DECREASES(n + 1 - i)
  while (i < n + 1) { i = i + 1; } }
