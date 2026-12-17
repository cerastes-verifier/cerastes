// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (question 597): the byte-equality helper over plain `char` with both `ensures` proved by its own recursion: `!r || forall(same_at, a, b, i, n)` and the converse `r || !forall(same_at, a, b, i, n)` (a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`); S61 (c)'s `bytes_equal`
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: verifies in both modes (the helper is proved by its own recursion: S61 (c), 4.9 s)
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
