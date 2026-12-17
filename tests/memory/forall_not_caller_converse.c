// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: a caller uses the converse `forall ==> r` of the helper's second `ensures`: `CERASTES_CHECK(eq(x, x, 0, n))` from a read range parameter, and on two equal local arrays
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

void self_equal(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(cerastes_reads_range(x, n))
{
  CERASTES_CHECK(eq(x, x, 0, n));
  (void)x;
  (void)n;
}

void equal_locals(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 2};
  CERASTES_CHECK(eq(a, b, 0, 2));
  (void)a[0];
  (void)b[0];
}
