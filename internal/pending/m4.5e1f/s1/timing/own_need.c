#include "hdr.h"
// the same, correct, and it needs the least
void copyish(const int *p, int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_owns_range(q, n))
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  peek(p, n);
  q[0] = 1;
}
