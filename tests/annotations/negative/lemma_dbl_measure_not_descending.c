// expect: error termination @ L25
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (iii) (S60 (d) `s60_d_bad_lemma_measure_fail.vpr`): a recursive lemma whose measure does not descend fails termination at the recursive call (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `termination` at the marked line (the measure is the constant 2000, which does not descend at the recursive call). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_DECREASES(2000)
{
  if (n != 0) {
    dbl_is_twice(n - 1);  // <- here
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
