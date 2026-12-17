// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp(a, b) == 0 && strlen(c) > 0` in one full expression (two string calls over different arrays): both calls' results are used, in order
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned; waits for the lint-owner's fix]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int both(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[4] = "abc";
  char b[4] = "abc";
  char c[2] = "x";
  if (strcmp(a, b) == 0 && strlen(c) > 0)
  {
    return 1;
  }
  return 0;
}
