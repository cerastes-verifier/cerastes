#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box { int *p; int k; };
void f(struct box *b, int n)
    CERASTES_REQUIRES(cerastes_owns(*b) && cerastes_owns(*b->p) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*b) && cerastes_owns(*b->p))
{
  int *r = b->p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
}

int cerastes_s11_unit_int(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
