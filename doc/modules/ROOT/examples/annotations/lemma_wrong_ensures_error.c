// expect: error postcondition @ L26
// mode: c23, c++20
// The lemma's ensures leaves out the case x > hi, where clamp is hi and not x: the path that falls off the end of the lemma does not prove it.
// Derived from tests/annotations/negative/lemma_else_postcondition.c.
// tag::source[]
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE int clamp(int x, int lo, int hi)
    CERASTES_REQUIRES(lo <= hi)
    CERASTES_ENSURES(r, lo <= r && r <= hi)
{
  return x < lo ? lo : (x > hi ? hi : x);
}

CERASTES_LEMMA(void clamp_fixed(int x, int lo, int hi)
    CERASTES_REQUIRES(lo <= hi)
    CERASTES_ENSURES(x < lo || clamp(x, lo, hi) == x)
{
  if (x < lo) {
    return;
  } else {
    CERASTES_CHECK(hi < x || clamp(x, lo, hi) == x);
  }
})
// end::source[]
