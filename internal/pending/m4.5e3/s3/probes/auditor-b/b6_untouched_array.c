#include "h.h"
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[3];
  v[0].x = 0;
  v[1].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_small, v, 3))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  return 0;
}
