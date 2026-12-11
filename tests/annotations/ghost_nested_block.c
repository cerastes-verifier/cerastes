// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 13 (b) and 15: a ghost local in each arm of an `if` and in a nested block, the same name `g` in all three (an integer in two, a sequence in one): each lives to the end of its block
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twin: negative/ghost_nested_block_wrong_sibling.c)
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
    CERASTES_CHECK(g == x + 100 && y == x + 1);
  }
  {
    CERASTES_GHOST(cerastes_seq(int) g = cerastes_seq_of(int, 7));
    CERASTES_CHECK(cerastes_seq_len(g) == 1);
  }
  return y;
}
