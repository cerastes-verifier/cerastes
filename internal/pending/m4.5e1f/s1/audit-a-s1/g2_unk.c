#include "hdr.h"
// guard unknown: q may be null
void gunk(const int *p, int n, const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && (q == NULL || cerastes_reads_range(q, n)))
{
  keep_slot(&p[1]);
  peekg(q, n);
  CERASTES_CHECK(n == 12345); // false: L8
}
