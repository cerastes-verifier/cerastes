// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/vlibc/string_strcmp_and_strlen.c
// Pins: 0075 item 14: the third array is the empty string, so `strlen(c) > 0` is false and the function returns 0 where it claims 1: postcondition at the `return 0;`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return 0
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int both(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[4] = "abc";
  char b[4] = "abc";
  char c[2] = "";
  if (strcmp(a, b) == 0 && strlen(c) > 0)
  {
    return 1;
  }
  return 0;  // <- here
}
