// expect: verified
// expect: native-ok
// mode: c23, c++20
// A lemma is a function that is ghost code: it proves a fact by induction, with a recursive call under a measure, and a call of it gives the caller the fact.
// Derived from tests/annotations/lemma_dbl_twice.c.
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

// tag::lemma[]
CERASTES_LEMMA(void dbl_is_twice(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(dbl(n) == 2 * n)
    CERASTES_DECREASES(n)
{
  if (n != 0) {
    dbl_is_twice(n - 1);
  }
})
// end::lemma[]

// tag::call[]
int use_dbl(int k)
    CERASTES_REQUIRES(0 <= k && k <= 1000)
    CERASTES_ENSURES(r, r == 2 * k)
{
  CERASTES_GHOST(dbl_is_twice(k));
  CERASTES_CHECK(dbl(k) == 2 * k);
  return k + k;
}
// end::call[]
// end::source[]
