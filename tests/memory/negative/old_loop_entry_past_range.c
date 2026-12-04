// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, audit A4 f10, -DONLYOLD): the quantifier `cerastes_forall(oldpos, a, n + 1)` over a pure function whose only read is the entry value `cerastes_old(a[k])` reaches `a[n]`, one past the range the `requires` owns: the entry framing `permission` row ("reads the entry value of `a[k]`, which no range of the function's `requires` owns") at the invariant (with a plain read as well, the plain read's row "which this loop does not hold" comes first)
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: one permission at the invariant line, both modes
#include <cerastes.h>

CERASTES_PURE bool oldpos(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

void f(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldpos, a, n + 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
