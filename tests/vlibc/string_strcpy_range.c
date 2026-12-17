// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcpy` from a string parameter into an owned range of `strlen(src) + 1` elements: the first byte is the same (the quantifier over `strlen(src) + 1` elements), and both atoms are given back
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void copy_text(char *dst, const char *src)
    CERASTES_REQUIRES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1))
    CERASTES_ENSURES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1) && dst[0] == src[0])
{
  strcpy(dst, src);
}
