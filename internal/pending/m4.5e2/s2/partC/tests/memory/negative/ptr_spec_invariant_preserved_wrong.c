// expect: error invariant-preserved @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_invariant_walk.c
// Pins: 0065 item 7: the loop counts i but never steps q, so q == p + i is not preserved: invariant-preserved at the invariant clause (the pointer is not stepped; every other row holds)
// Pre-registered from record 0065 item 7 (Part C), before any run: invariant-preserved at the invariant
#include <cerastes.h>

int *seek(int *p, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && 0 <= m && m <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + n)
{
  int *q = p;
  int i = 0;
  (void)m;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i && p <= p + m)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return q;
}
