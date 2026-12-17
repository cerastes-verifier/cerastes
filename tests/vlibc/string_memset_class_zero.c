// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (S61 (c), the class `c == 0`): `memset(a, 0, 4)` on a local array and `memset(s, 0, n)` on a range with a symbolic `n`: the cells read back are 0
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void zero_fill(void)
{
  char a[4];
  memset(a, 0, 4);
  CERASTES_CHECK(a[1] == 0);
  CERASTES_CHECK(a[3] == 0);
}

char zero_range(char *s, size_t n)
    CERASTES_REQUIRES(n > 1 && cerastes_owns_range(s, n))
    CERASTES_ENSURES(r, cerastes_owns_range(s, n) && r == 0)
{
  memset(s, 0, n);
  return s[1];
}
