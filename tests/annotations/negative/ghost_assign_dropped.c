// expect: error check @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_chain.c
// Pins: 0074 item 15: the ghost assignment `a = b + 1` is left out: `a` still holds `x`, so `a == x + 2` fails (one error: the `check`)
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int chain(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  CERASTES_GHOST(int a = x);
  CERASTES_GHOST(int b = a + 1);
  CERASTES_CHECK(a == x + 2 && b == x + 1);  // <- here
  return x + 2;
}
