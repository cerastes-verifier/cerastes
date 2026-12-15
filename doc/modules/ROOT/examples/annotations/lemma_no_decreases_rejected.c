// expect: rejected cerastes-missing_decreases @ L18
// mode: c23, c++20
// A lemma that calls itself needs a decreases clause, like any recursive function: the proof by induction must end.
// Derived from tests/annotations/negative/lemma_dbl_no_decreases.c.
// tag::source[]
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
{
  if (n != 0) {
    dbl_is_twice(n - 1);
  }
})
// end::source[]
