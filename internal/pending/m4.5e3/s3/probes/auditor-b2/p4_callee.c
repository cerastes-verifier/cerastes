#include "h.h"
struct P ga[2];
void touch(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga));
int main(void)
{ int i = 0; ga[0].x = 0; ga[1].x = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { touch(); i = i + 1; }
  return 0; }
