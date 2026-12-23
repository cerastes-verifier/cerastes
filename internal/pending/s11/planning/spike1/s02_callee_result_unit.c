#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r));
void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *r = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  put(r);
  return 0;
}

int cerastes_s11_unit_int(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
