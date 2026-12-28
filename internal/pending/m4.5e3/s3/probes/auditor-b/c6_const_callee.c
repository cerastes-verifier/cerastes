#include "h.h"
void wr(struct P *q) CERASTES_REQUIRES(cerastes_owns_range(q, 2)) CERASTES_ENSURES(cerastes_owns_range(q, 2));
int g(void) CERASTES_ENSURES(r, r == 0)
{ const struct P v[2] = {{0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { wr((struct P *)v); i = i + 1; }
  return v[0].x; }
