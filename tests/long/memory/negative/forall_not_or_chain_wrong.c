// expect: error postcondition @ L20
// mode: c23, c++20
// timeout: 900
// twin: tests/memory/forall_not_or_chain.c
// Pins: 0075 item 14: the body is false on the empty range, so the chain `r || lax || !forall(..)` is false there for `lax == false`: postcondition at the return (the first clause still holds)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: postcondition at the return Moved to tests/long/ in M4.6 session 6 (record 0057, question 646: about 170 s of the 300 s limit on a quiet machine, timed out in a loaded full check; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays)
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
  return i == n ? false : (a[i] == b[i] && eq(a, b, i + 1, n, lax));  // <- here
}

void self_equal(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(cerastes_reads_range(x, n))
{
  CERASTES_CHECK(eq(x, x, 0, n, false));
  (void)x;
  (void)n;
}
