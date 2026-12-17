// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_strcmp_same.c
// Pins: 0075 item 14: `strcmp(x, x)` is claimed to be nonzero: postcondition at the return
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int same_array(void)
    CERASTES_ENSURES(r, r != 0)
{
  char x[4] = "abc";
  return strcmp(x, x);  // <- here
}
