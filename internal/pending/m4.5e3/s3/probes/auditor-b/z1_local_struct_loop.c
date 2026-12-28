#include "h.h"
int g(void) CERASTES_ENSURES(r, r == -1)
{ struct P s = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_nonneg, &s, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { s.x = -1; i = i + 1; }
  return s.x; }
