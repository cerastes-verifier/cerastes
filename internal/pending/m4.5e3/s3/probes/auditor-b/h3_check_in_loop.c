#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[3];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_zero, v, i))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = 0; CERASTES_CHECK(cerastes_forall(x_small, v, i + 2)); i = i + 1; }
  return v[0].x; }
