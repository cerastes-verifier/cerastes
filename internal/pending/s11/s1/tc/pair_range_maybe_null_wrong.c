#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int m, int n)
    CERASTES_REQUIRES(0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 1;
    if (a != NULL && i < m) {
      a[i] = 2;
    }
    i++;
  }
  CERASTES_CHECK(i == n + 1);
  free(p);
  return 0;
}
