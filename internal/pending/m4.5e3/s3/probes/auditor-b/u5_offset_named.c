#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, &v[2], 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return v[0].x; }
