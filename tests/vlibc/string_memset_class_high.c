// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (S61 (c), the class of `c` above 127): the byte is converted to plain `char`: `memset(a, 128, 4)` reads back -128, `200` reads back -56 and `255` reads back -1
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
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
  CERASTES_CHECK(a[2] == -56);
}

void c255(void)
{
  char a[4];
  memset(a, 255, 4);
  CERASTES_CHECK(a[3] == -1);
}
