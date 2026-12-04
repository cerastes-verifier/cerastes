// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/old_loop_assigned_other_param.c
// Pins: 0065 item 14 (D3, audit A4 issue 1, f15): the twin of old_loop_assigned_other_param.c whose `requires` drops `b == a + n`, so no atom of the `requires` owns `a[n]` at entry: `cerastes_forall(oldeq, a, n + 1)` reads the entry value of `a[n]` and fails at the entry `permission` row at the invariant
// Pre-registered from record 0065 item 14 and audit A4 (f15, build/m4.5e2/s4/audit-A4/frame/f15_assigned_other.c) with the il-analyst's report 7, before any run in this file: one permission at the invariant line, both modes
#include <cerastes.h>

CERASTES_PURE bool oldeq(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* the requires owns a range through b, but b is not a + n */
void f(int *a, int n, int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns_range(b, 1))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldeq, a, n + 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  b = a;
  if (n > 0) {
    b[0] = 0;
  }
}
