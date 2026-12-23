// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 items 12 and 14 (`<cstring>`): `std::strcmp` of two equal local strings is 0 in a `.cpp`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in c++20 [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet] [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 229 s clean, twin 273 s clean (both timed out at 300 s loaded); `// timeout: 900`); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 1800
#include <cstring>
#include <cerastes.h>
#include <stddef.h>

int same_strings()
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = "abc";
  char b[4] = "abc";
  return std::strcmp(a, b);
}
