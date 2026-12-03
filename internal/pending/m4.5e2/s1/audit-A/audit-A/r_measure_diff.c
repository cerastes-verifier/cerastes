#include <cerastes.h>
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && n < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = p;
  int *e = p + n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(e - q)
  while (i < n) {
    i++;
    q = &q[1];
  }
  return 0;
}
