// expect: error uninitialized @ L18
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, audit A4, gate/uninit.c): the entry value of `a[k]` is read in the loop invariant (`cerastes_old(a[k])` over `k < i`), but `a` is a `must_init` parameter whose requires does not initialize the range: the entry flag row ("... which the function's `requires` does not initialize"), category uninitialized, at the invariant
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: one uninitialized at the invariant line, both modes
#include <cerastes.h>

CERASTES_PURE bool oldeq(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

void f(CERASTES_MUST_INIT int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldeq, a, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = 0;
    i = i + 1;
  }
}
