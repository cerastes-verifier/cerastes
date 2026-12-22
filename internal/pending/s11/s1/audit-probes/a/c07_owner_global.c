#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
CERASTES_OWNING int *gv;
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && gv != NULL)
    CERASTES_ENSURES(res, res == 0)
{
  *gv = 1;
  int *r = gv;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && gv != NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    if (*gv == 100) { abort(); }
    i++;
  }
  CERASTES_CHECK(*gv == 1);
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
