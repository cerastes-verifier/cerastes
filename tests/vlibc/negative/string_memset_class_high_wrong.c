// expect: error check @ L22
// mode: c23, c++20
// twin: tests/vlibc/string_memset_class_high.c
// Pins: 0075 item 14: `memset(a, 200, 4)` reads back -56, not 200: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void c128(void)
{
  char a[4];
  memset(a, 128, 4);
  CERASTES_CHECK(a[1] == -128);
}

void c200(void)
{
  char a[4];
  memset(a, 200, 4);
  CERASTES_CHECK(a[2] == 200);  // <- here
}

void c255(void)
{
  char a[4];
  memset(a, 255, 4);
  CERASTES_CHECK(a[3] == -1);
}
