// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/forall_guard_reads.c
// Pins: record 0086 item 8: the permission of an element is asked also where the guard that reads memory holds: the range is owned only where it does not
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int f(const int *p, int flag, const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && n >= 0 && (flag == 0 || cerastes_reads_range(a, n)) && *p == flag && (flag == 0 || cerastes_forall(nonneg, a, n)))
    CERASTES_ENSURES(r, cerastes_reads(*p) && (flag == 0 || cerastes_reads_range(a, n)) && r == 0)
{
  CERASTES_CHECK(*p == 0 || cerastes_forall(nonneg, a, n));
  (void)p;
  (void)flag;
  (void)a;
  (void)n;
  return 0;
}
