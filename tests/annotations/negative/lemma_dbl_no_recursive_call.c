// expect: error postcondition @ L27
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (S60 (d) `s60_d_bad_lemma_nocall_fail.vpr`): a recursive lemma without its recursive call fails its postcondition at the closing brace (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `postcondition` at the marked line (the recursive call is replaced by a check: `dbl(n) == 2 * n` is not provable without the hypothesis for `n - 1`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_CHECK(0 <= n - 1);
  }
})  // <- here

int use_dbl(int k)
    CERASTES_REQUIRES(0 <= k && k <= 1000)
    CERASTES_ENSURES(r, r == 2 * k)
{
  CERASTES_GHOST(dbl_is_twice(k));
  CERASTES_CHECK(dbl(k) == 2 * k);
  return k + k;
}
