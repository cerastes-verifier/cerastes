// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 8: the body writes element 2 but the ensures says element 1 holds `v` (the write is at the offset range's second slot)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one postcondition at the closing brace
#include <cerastes.h>

void wrong(int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == v)
{
  (void)n;
  p[2] = v;
}  // <- here
