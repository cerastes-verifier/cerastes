// expect: error out-of-bounds @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_strcpy_array.c
// Pins: 0075 item 14: the source array holds no zero: out-of-bounds at the call (precedent str_call_array_no_terminator.c)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: out-of-bounds at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char copy_abc(void)
    CERASTES_ENSURES(r, r == 'c')
{
  char src[3] = {'a', 'b', 'c'};
  char dst[4];
  char *p = strcpy(dst, src);  // <- here
  CERASTES_CHECK(dst[1] == 'b');
  return p[2];
}

void copy_within(void)
{
  char a[8] = "abc";
  strcpy(&a[4], a);
  CERASTES_CHECK(a[4] == 'a');
}
