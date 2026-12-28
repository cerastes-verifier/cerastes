#include "h.h"
void g(CERASTES_MUST_INIT struct P *p, int n) CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_small, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = 0; i = i + 1; }
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; } }
