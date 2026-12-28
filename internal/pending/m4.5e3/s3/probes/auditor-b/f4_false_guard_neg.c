#include "h.h"
CERASTES_PURE bool unused_nonneg(int k, const struct I *p, int m) { return !(0 <= k && k < m) || p[k].used || p[k].v >= 0; }
void g(const struct I *p, const struct I *q)
    CERASTES_REQUIRES(q == p && cerastes_reads(q->v) && q->v >= 0 && cerastes_reads_range(p + 1, 0))
    CERASTES_ENSURES(cerastes_reads(q->v))
{ (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(unused_nonneg, p, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i = i + 1; } }
