// expect: error out-of-bounds @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_invariant_walk.c
// Pins: 0065 item 7: the invariant forms p + m, and the requires gives 0 <= m but not m <= n, so the obligation of the position ("this loop invariant forms p + m beyond ...") fails at the invariant clause; m is never changed and the ensures does not need it, so the loop and the ensures are correct and this is the one failing reason
// Pre-registered from record 0065 item 7 (Part C), before any run: out-of-bounds at the invariant. UNSURE: the category (out-of-bounds by 0065 item 7's "obligation line", or invariant-entry) and whether the obligation also fails at the back edge (two rows on one line, listed once: question 160)
#include <cerastes.h>

int *seek(int *p, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + n)
{
  int *q = p;
  int i = 0;
  (void)m;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i && p <= p + m)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i++;
  }
  return q;
}
