// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/char_array_local.c
// Pins: 0059 item 3: the elements 200, 48 and 7 of an unsigned char array sum to 255, not 256
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int local_u(void)
    CERASTES_ENSURES(r, r == 256)
{
  unsigned char a[3] = {200, 48, 0};
  a[2] = 7;
  return a[0] + a[1] + a[2];  // <- here
}
