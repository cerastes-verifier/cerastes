#include <cerastes.h>
#include <stddef.h>

int dist(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == n)
{
  int *e = p + n;
  int *q = p;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n)
  CERASTES_DECREASES(n - k)
  while (k < n) {
    q = q + 1;
    k = k + 1;
  }
  return (int)(e - p);
}
