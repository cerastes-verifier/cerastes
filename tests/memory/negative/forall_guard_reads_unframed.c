// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/forall_guard_reads.c
// Pins: record 0086 item 8: the guard reads an object the function does not hold
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int f(const int *p, int flag, const int *a, int n)
    CERASTES_REQUIRES(p != NULL && n >= 0 && cerastes_reads_range(a, n) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 0)
{
  CERASTES_CHECK(*p == 0 || cerastes_forall(nonneg, a, n));
  (void)p;
  (void)flag;
  (void)a;
  (void)n;
  return 0;
}
