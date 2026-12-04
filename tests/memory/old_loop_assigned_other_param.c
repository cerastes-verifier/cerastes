// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (D3, audit A4 issue 1, f15): the function assigns a parameter other than the one the quantifier reads (`b = a;` at the end, `b` owns the slot `a[n]` through `owns_range(b, 1) && b == a + n`): the loop has no place for the entry value of `a[n]` from `b`'s atom, but the entry places come from the requires, so `cerastes_forall(oldeq, a, n + 1)` over a pure function that reads `cerastes_old(a[k])` holds: verifies (before the fix a false permission sentence). The twin that assigns the quantified parameter itself: negative/old_loop_forall_reject_assigned_param.c, and the error twin negative/old_loop_assigned_other_param_unowned.c, whose `requires` drops `b == a + n` so that nobody owns `a[n]` at entry
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool oldeq(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* the requires owns a[n] through b's range atom; the function assigns b */
void f(int *a, int n, int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns_range(b, 1) && b == a + n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldeq, a, n + 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  b = a;
  if (n > 0) {
    b[0] = 0;
  }
}
