// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 8: the caller owns [0, m) with m >= 3 and lends [1, 4) to `set1` (n = 3 at offset 1): element 3 is outside what it holds, so the call needs a permission the caller does not hold (off by one in the callee's range at its offset)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one permission at the call ("calls `set1`, which needs to own `q[3]`...") UNSURE: one error or more at the call (the bound row may add one)
#include <cerastes.h>

int get1(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[1];
}

void set1(int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == v)
{
  (void)n;
  p[1] = v;
}

int caller(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m))
{
  (void)m;
  set1(q, 3, 7);  // <- here
  return 0;
}
