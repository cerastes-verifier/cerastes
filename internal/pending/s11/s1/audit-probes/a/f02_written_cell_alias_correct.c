#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *q, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(*q))
    CERASTES_ENSURES(res, res == 0 && cerastes_owns(*q))
{
  *q = 1;
  int *r = q;
  int *u = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*u))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 2;
    *u = 3;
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
