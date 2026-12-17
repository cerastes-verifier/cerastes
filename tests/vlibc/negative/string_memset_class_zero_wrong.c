// expect: error check @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memset_class_zero.c
// Pins: 0075 item 14: after `memset(a, 0, 4)` the check claims `a[1] == 1`: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void zero_fill(void)
{
  char a[4];
  memset(a, 0, 4);
  CERASTES_CHECK(a[1] == 1);  // <- here
  CERASTES_CHECK(a[3] == 0);
}

char zero_range(char *s, size_t n)
    CERASTES_REQUIRES(n > 1 && cerastes_owns_range(s, n))
    CERASTES_ENSURES(r, cerastes_owns_range(s, n) && r == 0)
{
  memset(s, 0, n);
  return s[1];
}
