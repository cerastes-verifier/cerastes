// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 items 12 and 14 (`<cstring>`, question 616): `std::strcpy` then `std::strlen` of the copy needs no `check`, in a `.cpp`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in c++20 [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <cstring>
#include <cerastes.h>
#include <stddef.h>


size_t copied()
    CERASTES_ENSURES(r, r == 3)
{
  char src[4] = "abc";
  char dst[4];
  std::strcpy(dst, src);
  return std::strlen(dst);
}
