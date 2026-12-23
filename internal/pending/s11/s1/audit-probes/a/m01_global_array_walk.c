#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int ga[4];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(res, cerastes_owns(ga) && res == 0)
{
  int *r = ga;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && r == ga + i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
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
