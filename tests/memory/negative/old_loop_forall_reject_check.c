// expect: rejected cerastes-old_outside_ensures @ L21
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, audit A4, gate/gate.c -DG=20; the gate's check arm): the form that inc_all's loop invariant accepts, `cerastes_old(a[k])` in the function of a `cerastes_forall`, written in a `CERASTES_CHECK` stays rejected (`old_outside_ensures`: "cerastes::old" can only be used in "cerastes::ensures"), at the CHECK line
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: one rejection at the marked line, both modes
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void f(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_CHECK(cerastes_forall(same, a, n));  // <- here
    i = i + 1;
  }
}
