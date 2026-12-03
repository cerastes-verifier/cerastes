#include <cerastes.h>
#include <stddef.h>

void zero(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = 0;
    q = q + 1;
    i = i + 1;
  }
}
