// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 8: the ensures observes element 1 (the range's first) but the body returns element 2: the ensures atom's read framing is at the offset, so a postcondition about `p[1]` is checked, not assumed
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one postcondition at the return
#include <cerastes.h>

int wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[2];  // <- here
}
