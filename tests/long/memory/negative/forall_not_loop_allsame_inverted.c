// expect: error postcondition @ L33
// mode: c23, c++20
// timeout: 900
// twin: tests/memory/forall_not_loop_allsame.c
// Pins: 0075 item 14: the result is `i != n`, the opposite of `eq(a, b, 0, n)`: postcondition at the return (the loop and its invariant are unchanged)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: postcondition at the return Moved to tests/long/ in M4.6 session 8 (record 0057, answer 656: timed out again at 300 s in the Linux nightly, C23, ubuntu-26.04-clang20-gcc15 and ubuntu-26.04-gcc15-build; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays)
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
  return i != n;  // <- here
}
