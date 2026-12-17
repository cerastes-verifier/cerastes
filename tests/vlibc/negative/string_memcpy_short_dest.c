// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_port.c
// Pins: 0075 item 14: the destination array has six elements and the count is seven: `owns_range(dest, 7)` is not held: permission at the call (the terminator check is dropped: a constant index past a named array is rejected by the front end)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: permission at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[6];
  memcpy(buffer2, buffer1, 7);  // <- here
  CERASTES_CHECK(buffer2[5] == '!');
  CERASTES_CHECK(buffer2[0] == 'H');
}
