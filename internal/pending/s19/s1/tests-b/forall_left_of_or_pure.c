// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8 (b): a quantifier on the left of `||` in the `ensures` of a `pure` function
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool never(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_forall(nonneg, a, n) || !r)
{
  return n < 0 && a == NULL;
}
