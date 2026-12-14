// expect: error precondition @ L34
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_call_in_branch.c
// Pins: 0074 items 16 and 18 (the call's rows at the ghost statement's line, inside a block): the lemma's `requires n <= 1000` fails for `k <= 2000` at the call in the branch (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `precondition` at the marked line (the branch condition no longer bounds `k` by 1000 (the caller knows `k <= 2000`)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

int branchy(int k)
    CERASTES_REQUIRES(0 <= k && k <= 2000)
    CERASTES_ENSURES(r, r == k)
{
  if (k >= 0) {
    CERASTES_GHOST(dbl_is_twice(k));  // <- here
    CERASTES_CHECK(k <= 2000);
  }
  return k;
}
