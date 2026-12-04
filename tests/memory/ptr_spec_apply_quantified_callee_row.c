// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10, the last paragraph "Amended before the code" (session 3, 2026-12-04; question 543, audit round C-e's finding S1): an application of a `pure` function whose contract holds a quantified clause is rejected exactly where the base did not accept the argument, and the base accepted a MATRIX ROW (`m[1]`, `m[0]`) for a pointer parameter that the callee's atoms and quantified clauses do not name. Here `mu(a, u, n)` names `a` (`reads_range(a, n)`, `forall(nonneg, a, n)`) and not `u`, and it is applied with a row of a local matrix for `u` in a `check` (`m[1], m[0]`). The loop-invariant position is NOT pinned here: the Viper lint's application-guard rule (an older rule, which the frozen base lint applies to the same lines whatever this session's patches do) refuses the Viper of `mu(a, m[1], 1) == -1` in a loop invariant over a local array, so the full check would fail on it; the form is the base's, not Part C's, and the lint gap is on S9's list. The rejected forms for the same unnamed parameter (`a + 1`, `&a[1]`) are in negative/ptr_spec_reject_apply_quantified_callee.c; the twin is negative/ptr_spec_apply_quantified_callee_row_wrong.c
// Pre-registered from the auditor's probes d03, d05 and d13 (build/m4.5e2/audit-C-e/d/: exit 0 in both modes at il-analyst report 19's build), before any run in this file: verifies; the arrays hold one element each (as in the twin) because the twin, at four and three elements, took 177 s and timed out at 300 s under load
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int mu(const int *a, const int *u, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
{
  return u == a ? a[0] : -1;
}

int in_check(void)
{
  int a[1] = {9};
  int m[2][1] = {{1}, {4}};
  CERASTES_CHECK(mu(a, m[1], 1) == -1);
  CERASTES_CHECK(mu(a, m[0], 1) == -1);
  return a[0] + m[0][0];
}
