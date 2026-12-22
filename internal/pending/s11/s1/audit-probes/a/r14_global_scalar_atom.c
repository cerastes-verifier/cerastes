#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int gx;
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(gx))
    CERASTES_ENSURES(res, cerastes_owns(gx) && res == 5)
{
  int *r = &gx;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || *r == 5))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 5;
    i++;
  }
  return gx;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
