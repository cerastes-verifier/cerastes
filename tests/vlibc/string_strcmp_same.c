// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp(x, x)` of one local array passed twice (two read shares of one array) is 0
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int same_array(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[4] = "abc";
  return strcmp(x, x);
}
