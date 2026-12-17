// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/vlibc/string_strcpy_array.c
// Pins: 0075 item 14 (`strcpy`'s source and destination do not overlap): `strcpy(&a[3], a)` writes `a[3]`, which the source string holds: permission at the call
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: permission at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char copy_abc(void)
    CERASTES_ENSURES(r, r == 'c')
{
  char src[4] = "abc";
  char dst[4];
  char *p = strcpy(dst, src);
  CERASTES_CHECK(dst[1] == 'b');
  return p[2];
}

void copy_within(void)
{
  char a[8] = "abc";
  strcpy(&a[3], a);  // <- here
  CERASTES_CHECK(a[4] == 'a');
}
