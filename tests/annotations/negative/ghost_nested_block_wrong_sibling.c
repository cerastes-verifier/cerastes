// expect: error check @ L22
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_nested_block.c
// Pins: 0074 item 15: in the `else` arm the ghost local `g` is `x + 100`, and the `check` claims `x` (the other arm's `g`): each block's `g` is its own
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` line of the `else` arm; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int blocks(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  int y = x;
  if (x > 10) {
    CERASTES_GHOST(int g = x);
    y = y + 1;
    CERASTES_CHECK(g == x && y == x + 1);
  } else {
    CERASTES_GHOST(int g = x + 100);
    y = y + 1;
    CERASTES_CHECK(g == x && y == x + 1);  // <- here
  }
  return y;
}
