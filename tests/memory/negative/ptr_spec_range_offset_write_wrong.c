// expect: error postcondition @ L15
// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 items 7 and 8 (the second function is the twin of the positive's `bump`: `cerastes_old(*(p + 1))` is the element read p[1] before the call, and the body adds 2): the first function: the body writes element 2 but the ensures says element 1 holds `v` (the write is at the offset range's second slot)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one postcondition at the closing brace
#include <cerastes.h>

void wrong(int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == v)
{
  (void)n;
  p[2] = v;
}  // <- here

void bump_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && -100 < p[1] && p[1] < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == cerastes_old(*(p + 1)) + 1)
{
  (void)n;
  p[1] = p[1] + 2;
}  // <- here
