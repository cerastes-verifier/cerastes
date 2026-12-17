// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 12 and 14 (the VeriFast port `memcpy.c`, ports.md 3.2): `memcpy` copies seven bytes of a local array into an UNINITIALIZED local array, `must_init` initializes the destination, and the reads after it hold the copied values (`'!'`, `'H'` and the terminator 0)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '!');
  CERASTES_CHECK(buffer2[0] == 'H');
  CERASTES_CHECK(buffer2[6] == 0);
}
