#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void f(int *q, int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(q, n))
    CERASTES_ENSURES(cerastes_owns_range(cerastes_old(q), cerastes_old(n)))
{
  int *e = q + n;
  CERASTES_INVARIANT(0 <= n && n <= cerastes_old(n) && q == cerastes_old(q) + (cerastes_old(n) - n))
  CERASTES_DECREASES(n)
  while (n > 0) {
    *q = 0;
    q++;
    n--;
  }
  if (q != e) { abort(); }
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
