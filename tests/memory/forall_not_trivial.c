// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: the lowering of the negation alone, no recursion and no positive clause: `r || !cerastes_forall(..)` with the body `return true`, over ranges that hold every index the quantified function reads (`b` is held for `m >= n` elements); the cheap probe of the new lowering. The parameters are `[[maybe_unused]]` (the annotations that use them expand to nothing natively)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool anything([[maybe_unused]] const char *a, [[maybe_unused]] const char *b, [[maybe_unused]] size_t i, [[maybe_unused]] size_t n, [[maybe_unused]] size_t m)
    CERASTES_REQUIRES(i <= n && n <= m && cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))
{
  return true;
}
