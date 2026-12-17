// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 items 12 and 14 (`<cstring>`): `std::memcmp` of equal arrays is 0 and of arrays that differ is not, in a `.cpp`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in c++20 [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <cstring>
#include <cerastes.h>
#include <stddef.h>


void equal_arrays()
{
  char a[2] = {1, 2};
  char b[2] = {1, 2};
  int r = std::memcmp(a, b, 2);
  CERASTES_CHECK(r == 0);
  (void)r;
}

void unequal_arrays()
{
  char a[2] = {1, 2};
  char b[2] = {1, 3};
  int r = std::memcmp(a, b, 2);
  CERASTES_CHECK(r != 0);
  (void)r;
}
