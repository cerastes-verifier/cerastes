#include "hdr.h"
// one read range and one owned range of the field; a false check after the lend
void copyish(const int *p, int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_owns_range(q, n))
{
  keep_slot(&p[1]);
  peek(p, n);
  CERASTES_CHECK(n == 12345); // false: L8
}
