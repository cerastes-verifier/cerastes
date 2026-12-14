// expect: error precondition @ L21
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 items 16 and 18 (the well-formedness rows of a lemma's contract: an application of a `pure` function in the `ensures` needs that function's `requires` under the lemma's own `requires`): `dbl(n)` is applied for `n <= 2000` while `dbl` requires `n <= 1000` (one error at the `ensures` line; the `ensures` itself is provable by the empty body for any `n`: `dbl`, applied out of its `requires`, reads as its default 0)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `precondition` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE int dbl(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 2 * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : 2 + dbl(n - 1);
}

CERASTES_LEMMA(void dbl_same(int n)
    CERASTES_REQUIRES(0 <= n && n <= 2000)
    CERASTES_ENSURES(0 <= dbl(n))  // <- here
{
})
