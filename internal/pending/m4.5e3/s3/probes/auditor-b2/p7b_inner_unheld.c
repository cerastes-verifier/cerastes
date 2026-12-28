#include "h.h"
struct P ga[2];
int g(void) CERASTES_ENSURES(r, r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && cerastes_forall(x_zero, ga, 2))
    CERASTES_DECREASES(2 - j)
    while (j < 2) { j = j + 1; }
    i = i + 1; }
  return 0; }
