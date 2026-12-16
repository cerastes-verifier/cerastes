// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/char_strinit_high_byte.c
// Pins: 0075 item 2: the byte 0xff of a string literal read through a plain char array is -1 (EDG holds it unsigned, the encoder maps 255 to -1), not 255
// Pre-registered from record 0075 item 2 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int high_c(void)
    CERASTES_ENSURES(r, r == 255)
{
  char s[] = "\xff";
  CERASTES_CHECK(s[1] == 0);
  return s[0];  // <- here
}
