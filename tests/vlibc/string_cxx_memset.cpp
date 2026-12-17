// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 items 12 and 14 (`<cstring>`): `std::memset` on a local array and the read after it in a `.cpp`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in c++20 [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <cstring>
#include <cerastes.h>
#include <stddef.h>


void test()
{
  char a[4];
  std::memset(a, 'x', 4);
  CERASTES_CHECK(a[3] == 'x');
}
