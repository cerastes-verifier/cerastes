// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8: a guard that reads memory, framed by its own rows, the range owned whatever the guard's value
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int f(const int *p, int flag, const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && n >= 0 && cerastes_reads_range(a, n) && *p == flag && (flag == 0 || cerastes_forall(nonneg, a, n)))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads_range(a, n) && r == 0)
{
  CERASTES_CHECK(*p == 0 || cerastes_forall(nonneg, a, n));
  (void)p;
  (void)flag;
  (void)a;
  (void)n;
  return 0;
}
