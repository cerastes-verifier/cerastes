// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (a lemma's `if`/`else`, `return;` and `check`): both paths of the lemma reach the postcondition, one by the early `return;`, one by falling off the end; the `ensures` is a disjunction that each path proves
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_return_postcondition.c, lemma_else_postcondition.c). UNSURE: (a) a `return;` in a lemma is accepted and its postcondition rows are at the `return` line; (b) `else` with a braced block holding a `check`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_ENSURES(x < lo || hi < x || clamp(x, lo, hi) == x)
{
  if (x < lo) {
    return;
  } else {
    CERASTES_CHECK(hi < x || clamp(x, lo, hi) == x);
  }
})
