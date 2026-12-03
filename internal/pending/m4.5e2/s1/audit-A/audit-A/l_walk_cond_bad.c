#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == 2)
{
  int *q = p;
  int *e = p + 3;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 3)
  CERASTES_DECREASES(3 - n)
  while (q < e && n < 3) {
    q = q + 1;
    n = n + 1;
  }
  return n;
}
