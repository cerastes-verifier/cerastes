// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, audit A4, misc.c -DP=2): the right shape `cerastes_old(a[k])` through the parameter `a`, but the function's `requires` holds NO range atom over `a` (only a cell atom, `n == 1 && owns(*a)`): the VIR check's text ("... reads the entry value through `a`, which is not a pointer parameter that the function never assigns or takes the address of and whose range its `requires` owns (M8, ...)") at the `cerastes_old` read in the pure function, as old_loop_forall_reject_local_copy.c
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: one rejection at the read in the pure function (L<n> of the marked line), both modes
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);  // <- here
}

void f(int *a, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_owns(*a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
