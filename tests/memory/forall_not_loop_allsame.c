// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (il-analyst-q's `allsame.c`, 13.9 s with the converse, over 300 s without it): a loop learns `forall(same_at, a, b, 0, i)` and the function's result must equal `eq(a, b, 0, n)`: the exit with `i == n` needs the converse (`forall ==> r`), the exit at a difference needs the first clause
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: verifies in both modes (about 14 s)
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

bool all_same(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == eq(a, b, 0, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(same_at, a, b, (size_t)0, i))
  CERASTES_DECREASES(n - i)
  while (i < n && a[i] == b[i]) {
    i++;
  }
  return i == n;
}
