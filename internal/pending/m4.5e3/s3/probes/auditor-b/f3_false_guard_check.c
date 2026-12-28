#include "h.h"
void g(const struct I *p, const struct I *q)
    CERASTES_REQUIRES(q == p && cerastes_reads(q->v) && cerastes_reads_range(p + 1, 0))
    CERASTES_ENSURES(cerastes_reads(q->v))
{ (void)q;
  CERASTES_CHECK(cerastes_forall(used_nonneg, p, 1)); }
