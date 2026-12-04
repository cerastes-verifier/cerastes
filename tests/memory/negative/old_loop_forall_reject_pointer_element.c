// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, audit A4, misc.c -DP=6): the element read is a POINTER (`int *const *a`, `a[k] == cerastes_old(a[k])`), not a scalar: the encoder's `unsupported_annotation` text naming M8 at the invariant, as the by-value and cell shapes (old_loop_forall_reject_scalar.c)
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: one rejection at the invariant line, both modes
#include <cerastes.h>

CERASTES_PURE bool same(int k, int *const *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void f(int **a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
