// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: a caller learns from `eq(a, b, 0, n)` and `n > 0` that `a[0] == b[0]` (the first clause `!r || forall`), the partner of forall_not_caller_differ.c
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool eq(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && eq(a, b, i + 1, n));
}

void first_same(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && eq(a, b, 0, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
{
  CERASTES_CHECK(a[0] == b[0]);
  (void)a;
  (void)b;
  (void)n;
}
