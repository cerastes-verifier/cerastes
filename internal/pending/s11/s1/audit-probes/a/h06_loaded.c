#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int **pp, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(res, cerastes_owns(*pp) && cerastes_owns(**pp))
{
  int *r = *pp;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = i;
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
