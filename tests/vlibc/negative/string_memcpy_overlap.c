// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_adjacent.c
// Pins: 0075 item 14 (`memcpy`'s source and destination do not overlap): `memcpy(&a[2], &a[0], 3)` shares `a[2]`: the owned destination and the read source cannot both hold it: permission at the call
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: permission at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int halves(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[6] = {1, 2, 3, 0, 0, 0};
  memcpy(&a[2], &a[0], 3);  // <- here
  return a[3] == 1 && a[5] == 3;
}
