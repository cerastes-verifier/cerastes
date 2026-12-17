// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/forall_not_caller_converse.c
// Pins: 0075 item 14: the helper has ONLY the first clause (`!r || forall`), so a caller cannot learn `eq(x, x, 0, n)` for a symbolic `n` (it needs the converse `forall ==> r`: the body unfolds one step only, the recursion needs the induction the second clause carries): check at the `CERASTES_CHECK`
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: check at the check
// Corrected after the first run on frozen/q (question 160): the first version checked `n > 0` from `!eq(a, b, 0, n)`, which VERIFIED, soundly: `eq` is a `pure` function with a body, which Silicon unfolds, so `!eq(a, b, 0, n)` gives `n != 0` by the definition (`i == n || ...`) with no converse. The claim now needs the induction: `eq(x, x, 0, n)` for a read range `x` and symbolic `n` (the claim of forall_not_caller_converse.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool eq(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && eq(a, b, i + 1, n));
}

void self_equal(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(cerastes_reads_range(x, n))
{
  CERASTES_CHECK(eq(x, x, 0, n));  // <- here
  (void)x;
  (void)n;
}
