// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 12 and 14: `memcpy` with a range pair (`owns_range`/`reads_range`, the first byte equal), with a string source copied with its terminator (`dst[strlen(src)] == 0`: the count is `strlen(src) + 1`) and into an offset of a local array (`&d[2]`, an uninitialized array: the copied cell is read back)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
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
    CERASTES_ENSURES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1) && dst[cerastes_strlen(src)] == 0)
{
  size_t n = strlen(src) + 1;
  memcpy(dst, src, n);
}

int into_middle(void)
    CERASTES_ENSURES(r, r == 2)
{
  char s[4] = {1, 2, 3, 4};
  char d[6];
  memcpy(&d[2], s, 4);
  return d[3];
}
