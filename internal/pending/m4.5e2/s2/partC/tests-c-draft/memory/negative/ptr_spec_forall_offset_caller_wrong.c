// expect: error precondition @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 item 10: the caller's element 1 is negative, so the quantified requires over `a + 1` (elements 1 and 2) fails at the call
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one precondition at the call
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[1];
}

int caller(void)
{
  int a[3] = {1, -2, 3};
  return second(a, 3);  // <- here
}
