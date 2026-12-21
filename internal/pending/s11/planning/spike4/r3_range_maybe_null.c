#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, n)))
    CERASTES_ENSURES(r, a == NULL || cerastes_owns_range(a, n))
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
    if (a != NULL) {
      a[i] = 2;
    }
    i++;
  }
  free(p);
  return 0;
}
