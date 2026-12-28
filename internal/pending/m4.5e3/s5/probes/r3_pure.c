#include "../hdr.h"
CERASTES_PURE int rd(const int *n)
    CERASTES_REQUIRES(cerastes_reads(*n))
{
  return *n;
}
#define CNT(n) rd(n)
CERASTES_PREDICATE bool pk(const int *a, const int *n)
{
  return cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n); // <- R
}
CERASTES_PURE bool hn(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4)
    CERASTES_ENSURES(r, r || !cerastes_forall(nonneg, a, *n)) // <- R
{
  return *n > 0 && a[0] < 0;
}
CERASTES_PURE bool an(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4)
{
  return cerastes_forall(nonneg, a, *n); // <- R
}
void m1(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(nonneg, a, CNT(n))) // <- R
{ (void)a; (void)n; }
void m2(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4)
{
  CERASTES_CHECK(an(a, n) || !cerastes_forall(nonneg, a, *n));
}
