#include <cerastes.h>
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 < n && n < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*(p + 1)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}
