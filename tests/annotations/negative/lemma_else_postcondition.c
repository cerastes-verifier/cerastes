// expect: error postcondition @ L27
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_if_else_return.c
// Pins: 0074 item 16 and 18 (the postcondition rows at a lemma's closing brace): on the fall-through path (x >= lo and x > hi) `clamp` is `hi`, not `x`, so the `ensures` fails at the closing brace; the `return;` path still proves it (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `postcondition` at the marked line (the `ensures` drops the disjunct `hi < x`, so the fall-through path with x > hi violates it). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
})  // <- here
