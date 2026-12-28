#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[2] = {{0, 0}, {0, 0}};
  struct P w[2];
  w[0].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, v, 2) && cerastes_forall(x_small, w, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
