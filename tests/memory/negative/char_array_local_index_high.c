// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/char_array_local.c
// Pins: 0059 item 4: i <= 3 lets the read a[i] of a three-element unsigned char array reach the index 3 (the index is a variable: a constant one is EDG's subscript_out_of_range)
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
int pick(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char a[3] = {200, 48, 7};
  int v = a[i];  // <- here
  return v - v;
}
