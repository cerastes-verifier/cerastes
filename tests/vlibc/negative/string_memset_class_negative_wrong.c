// expect: error check @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memset_class_negative.c
// Pins: 0075 item 14: `memset(a, -1, 4)` stores the byte 255 as plain `char`, which is -1: the check claims the cell is 255: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void minus_one(void)
{
  char a[4];
  memset(a, -1, 4);
  CERASTES_CHECK(a[0] == 255);  // <- here
  CERASTES_CHECK(a[3] == -1);
}

void minus_128(void)
{
  char b[4];
  memset(b, -128, 4);
  CERASTES_CHECK(b[2] == -128);
}
