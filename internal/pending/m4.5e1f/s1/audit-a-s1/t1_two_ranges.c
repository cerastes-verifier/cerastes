#include "hdr.h"
// two read ranges that may be one; no guard; a false check after the lend of the second
void two(const int *p, int n, const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads_range(q, n))
{
  keep_slot(&p[1]);
  peek(q, n);
  CERASTES_CHECK(n == 12345); // false: L8
}
