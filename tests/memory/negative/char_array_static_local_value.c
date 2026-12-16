// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/char_array_static_local.c
// Pins: 0063 items 7 and 9: the entry value of a static local array is unknown (the function does not know that no earlier call wrote it), so r == 1 does not follow from the initializer {0}
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int next_u(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == 1)
{
  static unsigned char c[3] = {0};
  int v = c[i];
  if (v < 0 || v > 99) {
    v = 0;
  }
  c[i] = v + 1;
  return c[i];  // <- here
}
