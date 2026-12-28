#include "h.h"
struct P gg;
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int g(const struct P *p)
    CERASTES_REQUIRES(cerastes_owns(gg) && p == &gg && cerastes_reads_range(p + 1, 0))
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_owns(gg) && r > 0)
{ (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_pos, p, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { struct P t = {-1, 0}; gg = t; i = i + 1; }
  return gg.x; }
