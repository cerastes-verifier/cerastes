// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_strcpy_string.c
// Pins: 0075 item 14: the bound is `strlen(s) <= 16`: a 16-byte string needs 17 bytes with its terminator: `owns_range(dest, strlen(src) + 1)` is not held: permission at the call
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: permission at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char first_copy(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 16)
    CERASTES_ENSURES(r, cerastes_string(s) && r == s[0])
{
  char buf[16];
  strcpy(buf, s);  // <- here
  return buf[0];
}
