// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_after_strcpy.c
// Pins: 0075 item 14: the length of the copy is claimed to be 2: postcondition at the return
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


size_t copied_len(void)
    CERASTES_ENSURES(r, r == 2)
{
  char src[4] = "abc";
  char dst[4];
  strcpy(dst, src);
  return strlen(dst);  // <- here
}
