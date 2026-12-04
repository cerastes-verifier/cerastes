// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_quantified_callee_row.c
// Pins: 0065 item 10, the last paragraph "Amended before the code" (question 543, audit round C-e's finding S1): the twin of ptr_spec_apply_quantified_callee_row.c, so that the application with a matrix row for the unnamed parameter is CHECKED and not dropped: the row `m[1]` is not the array `a`, so `mu(a, m[1], 1)` is -1 and the claim `== 9` (the value `a[0]` would give if the row were taken for `a`) fails: one check error at the application
// Pre-registered from the auditor's probe d10 (exit 1, one error at its L5 in both modes), before any run in this file: one error, both modes; the arrays hold one element each because the first draft (four and three elements) took 177 s alone and timed out at 300 s under load, and one element gives the same error in 10 s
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
  CERASTES_CHECK(mu(a, m[1], 1) == 9);
  return a[0] + m[0][0];
}
