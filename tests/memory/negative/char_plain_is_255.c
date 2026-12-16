// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/char_plain_is_signed.c
// Pins: 0075 item 1 (the wrong-sign twin): plain char is signed, so the byte 0xff read from a plain char array is -1, not 255
// Pre-registered from record 0075 item 1 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int plain_c(void)
    CERASTES_ENSURES(r, r == -1)
{
  char a[1] = {-1};
  CERASTES_CHECK(a[0] == 255);  // <- here
  return a[0];
}
