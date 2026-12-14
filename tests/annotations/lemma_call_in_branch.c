// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (a lemma call directly in a block, here the braced block of an `if`): the lemma's `requires k <= 1000` holds on that branch only (path condition), and its `ensures` is used inside the branch
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_call_in_branch_precondition.c). UNSURE: none beyond the lemma's (the call's rows use the branch's path condition). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  if (k <= 1000) {
    CERASTES_GHOST(dbl_is_twice(k));
    CERASTES_CHECK(dbl(k) == 2 * k);
  }
  return k;
}
