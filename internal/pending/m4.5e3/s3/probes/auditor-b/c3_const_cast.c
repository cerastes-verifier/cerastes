#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ const struct P v[2] = {{0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { struct P *q = (struct P *)&v[i]; q->x = 5; i = i + 1; }
  CERASTES_CHECK(cerastes_forall(x_zero, v, 2));
  return v[0].x; }
