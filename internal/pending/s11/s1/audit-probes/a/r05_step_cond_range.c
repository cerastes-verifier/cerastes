#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, n)))
    CERASTES_ENSURES(res, (a == NULL || cerastes_owns_range(a, n)))
{
  if (a == NULL) { return 0; }
  int *r = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && r == a + i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = i;
    r++;
    i++;
  }
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
