#include "h.h"
struct P ga[2];
int g(int *q) CERASTES_REQUIRES(cerastes_owns(*q) && (*q <= 0 || cerastes_owns(ga))) CERASTES_ENSURES(r, r == 0)
{ int i = 0; *q = 1;
  CERASTES_INVARIANT(0 <= i && i <= 2 && *q == 1 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
