// expect: error precondition @ L35
// expect: error check @ L42
// expect: error precondition @ L50
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_quantified_callee_second_pointer.c
// Pins: 0065 item 10, the paragraph on question 543: the twin of ptr_spec_apply_quantified_callee_second_pointer.c, so that the second pointer is CHECKED and not dropped: a caller whose shifted interval holds a negative cell fails the callee's `requires` (a precondition at the call), a check over a pointer variable `q = a + 1` whose value is wrong (`firstnn(q, 3) == 3`, the value being 2: check) and one whose last cell is negative (the callee's precondition `forall(nonneg, q, 3)` at the check)
// Pre-registered from the auditor's probe b6a (the caller) and il-analyst report 18's w2_check (the check's shape), before any run in this file: one error each, both modes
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
  int a[4] = {1, 2, 3, -4};
  return second_pointer(a, a + 1, 4);  // <- here
}

int check_value(void)
{
  int a[4] = {-1, 2, 3, 4};
  [[maybe_unused]] const int *q = a + 1;
  CERASTES_CHECK(firstnn(q, 3) == 3);  // <- here
  return a[0];
}

int check_negative_cell(void)
{
  int a[4] = {1, 2, 3, -4};
  [[maybe_unused]] const int *q = a + 1;
  CERASTES_CHECK(firstnn(q, 3) == 2);  // <- here
  return a[0];
}
