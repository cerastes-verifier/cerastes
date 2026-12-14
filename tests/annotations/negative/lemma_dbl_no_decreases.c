// expect: rejected cerastes-missing_decreases @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 items 16 and 18 (iii): a lemma that calls itself with no `decreases` is rejected (`missing_decreases`, as for a function: decision 0013 item 4), at the lemma's line; the `decreases` clause is replaced by another `ensures` so no line moves
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-missing_decreases` at the marked line (a recursive lemma without `decreases`). UNSURE: (a) the tag is `cerastes-missing_decreases` (record 0074 item 18 (iii) names it) and not `cerastes-ghost`; (b) the line is the lemma's first line (the function's definition line, as in `reject_missing_decreases_function.c`), not the recursive call's. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

CERASTES_LEMMA(void dbl_is_twice(int n)  // <- here
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(dbl(n) == 2 * n)
    CERASTES_ENSURES(0 <= n)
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
