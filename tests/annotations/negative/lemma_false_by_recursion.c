// expect: error termination @ L25
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (iii) (`false` proved by non-termination; S60 (d) `s60_d_bad_lemma_decrease_fail.vpr`): a lemma that proves a false statement by calling itself on the same `n` under `decreases n` fails termination at the call; the false `ensures` is then assumed, so the lemma's own postcondition and the caller's (changed) `check` hold (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `termination` at the marked line (the lemma claims a false `ensures` (`2 * n + 1`) and proves it by calling itself with the SAME argument: the circular proof is stopped only by the measure). UNSURE: no postcondition error besides the termination one (the recursive call's assumed `ensures` is exactly the lemma's `ensures`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_ENSURES(dbl(n) == 2 * n + 1)
    CERASTES_DECREASES(n)
{
  if (n >= 0) {
    dbl_is_twice(n);  // <- here
  }
})

int use_dbl(int k)
    CERASTES_REQUIRES(0 <= k && k <= 1000)
    CERASTES_ENSURES(r, r == 2 * k)
{
  CERASTES_GHOST(dbl_is_twice(k));
  CERASTES_CHECK(dbl(k) == 2 * k + 1);
  return k + k;
}
