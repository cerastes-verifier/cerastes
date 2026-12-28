#include "h.h"
struct P ga[2];
int main(void)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { ga[i].y = 0; if (i == 1) { ga[i].x = 3; } i = i + 1; }
  return 0; }
