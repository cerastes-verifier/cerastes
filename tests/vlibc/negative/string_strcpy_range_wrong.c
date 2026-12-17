// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_strcpy_range.c
// Pins: 0075 item 14: `copy_text` claims `dst[0] != src[0]` after the copy: postcondition at the closing brace
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the closing brace
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void copy_text(char *dst, const char *src)
    CERASTES_REQUIRES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1))
    CERASTES_ENSURES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1) && dst[0] != src[0])
{
  strcpy(dst, src);
}  // <- here
