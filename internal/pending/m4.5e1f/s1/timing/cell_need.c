#include "hdr.h"
// the same, correct, and it needs the least: two keeps
void one(const int *p, int n, const int *x)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads(*x))
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  peek(p, n);
}
