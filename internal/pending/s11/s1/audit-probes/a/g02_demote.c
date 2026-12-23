#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void demote(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns(*p));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  int *r = (int *)malloc(sizeof(int));
  if (r == NULL) { return -1; }
  *r = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 0) { demote(r); }
    *r = 9;
    i++;
  }
  CERASTES_CHECK(*r == 1);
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
