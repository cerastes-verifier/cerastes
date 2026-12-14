// expect: error precondition @ L24
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (a call's rows at the ghost statement, a lemma's call of ITSELF): the recursive call's `requires` row (`0 <= n - 1`) fails because the `if (n != 0)` guard of the twin is gone: for `n == 0` the call is made with -1 (one error at the call; the measure `n` is bounded below by zero by the `requires`, which is checked first)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `precondition` at the marked line (the self-call without its guard violates the lemma's own `requires 0 <= n`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  dbl_is_twice(n - 1);  // <- here
})

int use_dbl(int k)
    CERASTES_REQUIRES(0 <= k && k <= 1000)
    CERASTES_ENSURES(r, r == 2 * k)
{
  CERASTES_GHOST(dbl_is_twice(k));
  CERASTES_CHECK(dbl(k) == 2 * k);
  return k + k;
}
