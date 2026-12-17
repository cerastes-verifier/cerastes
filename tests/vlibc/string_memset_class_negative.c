// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (S61 (c), the class of negative `c`): `memset(a, -1, 4)` and `memset(b, -128, 4)` store the byte as plain `char`: the cells read back are -1 and -128
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void minus_one(void)
{
  char a[4];
  memset(a, -1, 4);
  CERASTES_CHECK(a[0] == -1);
  CERASTES_CHECK(a[3] == -1);
}

void minus_128(void)
{
  char b[4];
  memset(b, -128, 4);
  CERASTES_CHECK(b[2] == -128);
}
