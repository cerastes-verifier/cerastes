#include "h.h"
struct P ga[2];
int main(void)
{ int i = 0; struct P b[2]; b[0].x = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, i) && cerastes_forall(x_zero, b, i))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { ga[i].x = 0; i = i + 1; }
  return ga[1].x; }
