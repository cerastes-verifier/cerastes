// expect: error precondition @ L23
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_quantified_callee_row.c
// Pins: record 0067 item 10: closes the S55 survivor groups "assert-dropped and guard-true of the value row of a quantified callee clause at a `check`" (ptr_spec_apply_quantified_callee_row_wrong.c's rows 115 and 114 to 115): the array's only element is -9, so the callee's `forall(nonneg, a, n)` fails at its value row and at no other row of the application
// Pre-registered from record 0067 item 10, before any run: one `precondition` at the check in both modes. UNSURE: the check's own claim may also fail (a second error, `check`, at the same line; the first run decides)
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
  int a[1] = {-9};
  int m[2][1] = {{1}, {4}};
  CERASTES_CHECK(mu(a, m[1], 1) == -9);  // <- here
  return a[0] + m[0][0];
}
