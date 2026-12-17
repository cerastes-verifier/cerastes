// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 12 and 14: two adjacent, non-overlapping sub-ranges of one array, `memcpy(&a[3], &a[0], 3)`: the source and the destination are separate shares of one block and both halves are read after
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int halves(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[6] = {1, 2, 3, 0, 0, 0};
  memcpy(&a[3], &a[0], 3);
  return a[3] == 1 && a[5] == 3;
}
