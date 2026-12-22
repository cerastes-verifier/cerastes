#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box { int k; CERASTES_OWNING int *p; };
int f(struct box *b, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(*b) && b->p != NULL)
    CERASTES_ENSURES(res, cerastes_owns(*b) && b->p != NULL)
{
  *b->p = 1;
  int *r = b->p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && b->p != NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    b->k = i;
    i++;
  }
  CERASTES_CHECK(*b->p == 1);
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
