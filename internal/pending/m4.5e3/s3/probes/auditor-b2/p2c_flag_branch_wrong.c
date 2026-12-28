#include "h.h"
struct P ga[2];
int g(int flag) CERASTES_REQUIRES(flag <= 0 || cerastes_owns(ga)) CERASTES_ENSURES(r, (flag <= 0 || cerastes_owns(ga)) && r == 0)
{ int i = 0; int r = 0;
  if (flag > 0) {
  ga[0].x = 0; ga[1].x = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { ga[i].x = i; i = i + 1; }
  r = ga[1].x; }
  return r; }
