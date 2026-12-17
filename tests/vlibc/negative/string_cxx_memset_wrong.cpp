// expect: error check @ L15
// mode: c++20
// twin: tests/vlibc/string_cxx_memset.cpp
// Pins: 0075 item 14: the cell read after `std::memset(a, 'x', 4)` is compared with `'y'`: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <cstring>
#include <cerastes.h>
#include <stddef.h>


void test()
{
  char a[4];
  std::memset(a, 'x', 4);
  CERASTES_CHECK(a[3] == 'y');  // <- here
}
