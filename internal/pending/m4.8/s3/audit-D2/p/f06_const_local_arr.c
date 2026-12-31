#include <cerastes.h>
#include <stdlib.h>
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 7)
{
  const int k[2] = {7, 8};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { *q = i; i = i + 1; }
  return k[0];
}
