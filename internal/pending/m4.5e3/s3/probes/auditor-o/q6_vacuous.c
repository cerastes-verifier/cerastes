#include "common.h"
// is anything vacuous after the loop: a false claim after a loop that carries kept_y must fail
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && p[0].y == 3)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0].y == 4)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
void g(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && p[0].y == 3)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0].y == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
