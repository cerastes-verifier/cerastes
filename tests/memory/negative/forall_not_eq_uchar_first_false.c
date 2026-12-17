// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_uchar.c
// Pins: 0075 item 14: over `unsigned char`, the body skips the byte comparison: `!r || forall(..)` is false: postcondition at the return
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: postcondition at the helper's return
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const unsigned char *a, const unsigned char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool eq(const unsigned char *a, const unsigned char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || eq(a, b, i + 1, n);  // <- here
}
