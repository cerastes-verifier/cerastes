#include "hdr.h"
// two read cells beside the range
void one(const int *p, int n, const int *x, const int *y)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads(*x) && cerastes_reads(*y))
{
  keep_slot(&p[1]);
  peek(p, n);
  CERASTES_CHECK(n == 12345); // false: L8
}
