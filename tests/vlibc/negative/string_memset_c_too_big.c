// expect: error precondition @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memset_symbolic.c
// Pins: 0075 item 14: the caller's `requires` drops `c <= 255`, so `memset`'s `requires` (`-128 <= c && c <= 255`) is not proved at the call: precondition at the call
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: precondition at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char set_one(char *s, size_t n, int c)
    CERASTES_REQUIRES(-128 <= c && n > 0 && cerastes_owns_range(s, n))
    CERASTES_ENSURES(r, cerastes_owns_range(s, n) && r == (c > 127 ? c - 256 : c))
{
  memset(s, c, n);  // <- here
  return s[0];
}
