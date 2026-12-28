#include "h.h"
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(used_nonneg, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return 0;
}
