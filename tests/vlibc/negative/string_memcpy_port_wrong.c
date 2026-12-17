// expect: error check @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_port.c
// Pins: 0075 item 14: the read after the copy is compared with `'?'`, not `'!'`: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '?');  // <- here
  CERASTES_CHECK(buffer2[0] == 'H');
  CERASTES_CHECK(buffer2[6] == 0);
}
