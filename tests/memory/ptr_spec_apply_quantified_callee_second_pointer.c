// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10, the paragraph "Amended before the code (session 3, 2026-12-04; question 543)": the workaround for the application the checker rejects (negative/ptr_spec_reject_apply_quantified_callee.c). A callee with a quantified clause (`firstnn`) is applied to a SECOND pointer that equals the offset pointer: in a contract `q == p + 1 && cerastes_forall(nonneg, q, n - 1) && firstnn(q, n - 1) >= 0` with a caller that passes `a, a + 1, 4`, and in a `check` a pointer variable `q = a + 1` (`firstnn(q, 3)`, whose clause the check establishes from the cells). The twin is negative/ptr_spec_apply_quantified_callee_second_pointer_wrong.c
// Pre-registered from il-analyst report 18's probes w1_contract and w2_check (both verified in both modes) and the auditor's b6a, before any run in this file (one function, `same_pointer` with `pf(q, q, n - 1)`, ended in an internal error at the first run and was removed): verifies
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int firstnn(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int second_pointer(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && q == p + 1 && cerastes_forall(nonneg, q, n - 1) && firstnn(q, n - 1) >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)p;
  (void)q;
  (void)n;
  return 0;
}

int use_second_pointer(void)
{
  int a[4] = {-1, 2, 3, 4};
  return second_pointer(a, a + 1, 4);
}

int check_variable(void)
{
  int a[4] = {-1, 2, 3, 4};
  [[maybe_unused]] const int *q = a + 1;
  CERASTES_CHECK(firstnn(q, 3) == 2);
  return a[0];
}
