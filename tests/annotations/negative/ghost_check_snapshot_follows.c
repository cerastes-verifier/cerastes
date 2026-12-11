// expect: error check @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: a ghost local holds the value at its initializer, not a name for the variable: after `y = y + 5` the `check` of `before == y` fails
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int bump(int x)
    CERASTES_REQUIRES(-100 < x && x < 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  int y = x;
  CERASTES_GHOST(int before = y);
  y = y + 5;
  CERASTES_CHECK(before == y);  // <- here
  return y;
}
