// expect: error out-of-bounds @ L14
// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/char_index_pointer.c
// Pins: 0060 item 10 (tests/memory/negative/range_index_bound_low_write.c): without 0 <= i in the requires the read may fall below the range: the bound row and the slot's permission each fail at the read
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int get_u(const unsigned char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)n;
  return p[i];  // <- here
}
