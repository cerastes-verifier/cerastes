#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 5)
{
  int x = 1;
  int *r = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || x == 5))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 5;
    i++;
  }
  return x;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
