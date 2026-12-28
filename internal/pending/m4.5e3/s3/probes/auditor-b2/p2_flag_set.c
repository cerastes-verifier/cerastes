#include "h.h"
struct P ga[2];
int g(int flag) CERASTES_REQUIRES(flag <= 0 || cerastes_owns(ga)) CERASTES_ENSURES(r, r == 0)
{ int i = 0; flag = 1;
  CERASTES_INVARIANT(0 <= i && i <= 2 && flag == 1 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
