#include "hdr.h"
struct Pt { int x; int y; };
// the same, correct, and it needs the least
void one(const int *p, int n, const struct Pt *s)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads(*s))
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  peek(p, n);
}
