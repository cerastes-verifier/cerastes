// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (GO-Q: `r || c || !F` groups as `(r || c) || !F`, the whole `ensures` clause, `L = r || lax`): the converse of the helper is weakened by a plain flag `lax`, `r || lax || !cerastes_forall(..)`, and is proved by the helper's own recursion; a caller with `lax == false` uses it (`CERASTES_CHECK(eq(x, x, 0, n, false))`)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: verifies in both modes (the lowering's guard is `!(r || lax)`; probe p05 accepts the chain)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool eq(const char *a, const char *b, size_t i, size_t n, bool lax)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r || lax || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && eq(a, b, i + 1, n, lax));
}

void self_equal(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(cerastes_reads_range(x, n))
{
  CERASTES_CHECK(eq(x, x, 0, n, false));
  (void)x;
  (void)n;
}
