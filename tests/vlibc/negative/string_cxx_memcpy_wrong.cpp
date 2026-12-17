// expect: error check @ L16
// mode: c++20
// twin: tests/vlibc/string_cxx_memcpy.cpp
// Pins: 0075 item 14: the byte read after `std::memcpy` is compared with `'?'`: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <cstring>
#include <cerastes.h>
#include <stddef.h>


void test()
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  std::memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '?');  // <- here
}
