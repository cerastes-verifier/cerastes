#include "hdr.h"
struct Pt { int x; int y; };
// one read range and one structure with two cells of the field; a false check after the lend
void one(const int *p, int n, const struct Pt *s)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads(*s))
{
  keep_slot(&p[1]);
  peek(p, n);
  CERASTES_CHECK(n == 12345); // false: L9
}
