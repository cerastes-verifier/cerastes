// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_int.c
// Pins: 0075 item 14: over `int`, the body is false on the empty range: the converse is false: postcondition at the return
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: postcondition at the return
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg_at(size_t k, const int *a, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] >= 0;
}

CERASTES_PURE bool all_nonneg(const int *a, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(nonneg_at, a, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(nonneg_at, a, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n ? false : (a[i] >= 0 && all_nonneg(a, i + 1, n));  // <- here
}
