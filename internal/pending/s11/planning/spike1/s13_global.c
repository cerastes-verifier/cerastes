#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int G;
void f(int n)
    CERASTES_REQUIRES(cerastes_owns(G) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(G))
{
  int *r = &G;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
}
