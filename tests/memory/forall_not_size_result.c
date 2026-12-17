// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `L` is any quantifier-free condition, here a comparison of a `size_t` result: `r == 0 || !cerastes_forall(..)` (a nonzero result says some byte differs) beside `r != 0 || cerastes_forall(..)` (the already accepted positive form); probe o07
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE size_t differ(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, r == 0 || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r != 0 || cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n ? 0 : (a[i] != b[i] ? 1 : differ(a, b, i + 1, n));
}
