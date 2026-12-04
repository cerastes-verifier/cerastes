// expect: error precondition @ L25
// mode: c23
// c-only: C23 folds `&*(p + 1)` to `p + 1` (session 3, settled with the advisor); C++ refuses it (ptr_spec_reject_forall_addr_deref.cpp)
// twin: tests/memory/ptr_spec_forall_addr_deref.c
// Pins: 0065 item 10 and session 3, settled with the advisor: C23 folds `&*(p + 1)` to `p + 1`, so the quantified requires covers elements 1 and 2: the caller's element 1 is negative and the call fails
// Pre-registered from record 0065 item 10 and session 3, settled with the advisor, before any run: one precondition at the call
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, &*(p + 1), n - 1))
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
