#include "h.h"
void keep_all(struct P *q) CERASTES_REQUIRES(cerastes_owns_range(q, 2)) CERASTES_ENSURES(true);
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[2] = {{0, 0}, {0, 0}};
  keep_all(v);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
