// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (S61 (c): every class of `c` at once): a symbolic `c` with `-128 <= c <= 255` and a symbolic `n > 0`: the first cell reads back `c` converted to plain `char`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char set_one(char *s, size_t n, int c)
    CERASTES_REQUIRES(-128 <= c && c <= 255 && n > 0 && cerastes_owns_range(s, n))
    CERASTES_ENSURES(r, cerastes_owns_range(s, n) && r == (c > 127 ? c - 256 : c))
{
  memset(s, c, n);
  return s[0];
}
