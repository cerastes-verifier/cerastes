#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  int *q = p;
  int n = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= n && n <= 4)
  CERASTES_DECREASES(4 - n)
  while (n < 4) {
    s = *q;
    q = q + 1;
    n = n + 1;
  }
  return s;
}
