// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/forall_not_or_chain.c
// Pins: 0075 item 14: the caller passes `lax == true`, where the chain `r || lax || !forall(..)` says nothing, so `eq(x, x, 0, n, true)` is not provable: check at the `CERASTES_CHECK` (the guard `!(r || lax)` of the lowered clause is a real premise)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: check at the check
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
  CERASTES_CHECK(eq(x, x, 0, n, true));  // <- here
  (void)x;
  (void)n;
}
