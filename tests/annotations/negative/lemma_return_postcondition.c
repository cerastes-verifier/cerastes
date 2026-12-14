// expect: error postcondition @ L23
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_if_else_return.c
// Pins: 0074 item 16 and 18 (the postcondition rows at a lemma's `return;`): on the path through `return;` (x < lo <= hi, so `hi < x` is false and `clamp` is `lo`, not `x`) the `ensures` fails at the `return;` line; the fall-through path (x >= lo) still proves it (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `postcondition` at the marked line (the `ensures` drops the disjunct `x < lo`, so the early-`return` path (x < lo) violates it). UNSURE: the error is at the `return;` line, as for a function's `return`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_ENSURES(hi < x || clamp(x, lo, hi) == x)
{
  if (x < lo) {
    return;  // <- here
  } else {
    CERASTES_CHECK(hi < x || clamp(x, lo, hi) == x);
  }
})
