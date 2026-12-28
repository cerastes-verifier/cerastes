#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P a[2]; int i = 0; a[0].x = 0; a[1].x = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, a, 3))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return a[0].x; }
