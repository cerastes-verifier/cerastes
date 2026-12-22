#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int n, int c)
    CERASTES_REQUIRES(2 <= n && n <= 100 && (c == 0 || cerastes_owns_range(a, n)))
    CERASTES_ENSURES(res, (c == 0 || cerastes_owns_range(a, n)))
{
  int x = 1;
  int *r = &x;
  if (c != 0) { a[1] = 1; r = &a[1]; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  if (c != 0) { CERASTES_CHECK(a[1] == 1); }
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
