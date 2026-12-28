#include "h.h"
void g(const struct I *p, const struct I *q)
    CERASTES_REQUIRES(q == p && cerastes_reads(q->used) && q->used && cerastes_reads_range(p + 1, 0))
    CERASTES_ENSURES(cerastes_reads(q->used))
{ (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(used_nonneg, p, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i = i + 1; } }
