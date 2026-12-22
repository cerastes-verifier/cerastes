#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int c, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && (c == 0 || cerastes_owns_range(a, 0)))
    CERASTES_ENSURES(r, (c == 0 || cerastes_owns_range(a, 0)))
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
    i++;
  }
  free(p);
  return 0;
}
