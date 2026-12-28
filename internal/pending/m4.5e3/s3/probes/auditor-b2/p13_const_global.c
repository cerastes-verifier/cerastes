#include "h.h"
const struct P gc[2] = {{0, 1}, {0, 2}};
int g(void) CERASTES_ENSURES(r, r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, gc, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return gc[1].x; }
