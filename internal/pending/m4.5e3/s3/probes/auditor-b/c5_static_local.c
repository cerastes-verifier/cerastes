#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ static struct P sv[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, sv, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { sv[i].x = 5; i = i + 1; }
  return 0; }
