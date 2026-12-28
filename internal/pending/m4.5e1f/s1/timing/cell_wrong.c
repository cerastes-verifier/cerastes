#include "hdr.h"
// one read range and one read cell of the field, which may lie in it; a false check after the lend
void one(const int *p, int n, const int *x)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads(*x))
{
  keep_slot(&p[1]);
  peek(p, n);
  CERASTES_CHECK(n == 12345); // false: L8
}
