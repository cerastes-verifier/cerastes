#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *r = NULL;
  r = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
}
