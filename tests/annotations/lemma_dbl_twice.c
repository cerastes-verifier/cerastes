// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 16 and 18 (an inductive fact over an integer, the smallest lemma with a measure): `dbl(n) == 2 * n` for a recursive `pure` function, proved by one recursive call under `decreases n`; the call in `use_dbl` gives the caller the fact (the `check`); also the model of the pins of item 16's refusals
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_dbl_no_recursive_call.c, lemma_dbl_no_decreases.c, lemma_dbl_measure_not_descending.c, lemma_false_by_recursion.c, lemma_dbl_requires_overflow.c). UNSURE: linear arithmetic only (no nonlinear terms); the `pure` function's own `ensures r <= 2 * n` is provable by induction through its own ensures. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

CERASTES_LEMMA(void dbl_is_twice(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(dbl(n) == 2 * n)
    CERASTES_DECREASES(n)
{
  if (n != 0) {
    dbl_is_twice(n - 1);
  }
})

int use_dbl(int k)
    CERASTES_REQUIRES(0 <= k && k <= 1000)
    CERASTES_ENSURES(r, r == 2 * k)
{
  CERASTES_GHOST(dbl_is_twice(k));
  CERASTES_CHECK(dbl(k) == 2 * k);
  return k + k;
}
