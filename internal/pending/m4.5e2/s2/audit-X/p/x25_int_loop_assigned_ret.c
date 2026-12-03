#include <cerastes.h>
#include <stddef.h>
int *f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q = &p[i];
    i = i + 1;
  }
  return q;
}
