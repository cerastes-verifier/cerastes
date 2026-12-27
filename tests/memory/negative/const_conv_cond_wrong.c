// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_cond.c
// Pins: a `?:` whose arms differ by `const` picks the arm the condition says, not the other
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

const int *pick(int c, int *a, const int *b)
    CERASTES_REQUIRES(cerastes_live(a) && cerastes_live(b))
    CERASTES_ENSURES(r, cerastes_live(a) && cerastes_live(b) && r == (c != 0 ? a : b))
{
  return c != 0 ? b : a;  // <- here
}
