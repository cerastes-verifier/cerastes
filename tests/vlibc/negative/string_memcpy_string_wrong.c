// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_sites.c
// Pins: 0075 item 14: `copy_string` claims that the terminator copied is 1: postcondition at the closing brace
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the closing brace of copy_string
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void copy_range(char *dst, const char *src, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && (n < 1 || dst[0] == src[0]))
{
  memcpy(dst, src, n);
}

void copy_string(char *dst, const char *src)
    CERASTES_REQUIRES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1))
    CERASTES_ENSURES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1) && dst[cerastes_strlen(src)] == 1)
{
  size_t n = strlen(src) + 1;
  memcpy(dst, src, n);
}  // <- here

int into_middle(void)
    CERASTES_ENSURES(r, r == 2)
{
  char s[4] = {1, 2, 3, 4};
  char d[6];
  memcpy(&d[2], s, 4);
  return d[3];
}
