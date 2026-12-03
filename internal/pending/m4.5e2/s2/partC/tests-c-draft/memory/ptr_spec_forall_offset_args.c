// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (S52 (e)): a quantifier over `p + 1` and over `&p[1]` as the pointer argument in a requires: the read class's base is the root and the offset joins the index (element 0 is NOT covered: the caller's `a[0]` is negative and the call verifies, which an offset dropped from the index would refuse); the callee reads `p[1]`, the first covered element
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies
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

int second_addr(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, &p[1], n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[1];
}

int caller(void)
    CERASTES_ENSURES(r, r >= 0)
{
  int a[3] = {-1, 2, 3};
  (void)second(a, 3);
  return second_addr(a, 3);
}
