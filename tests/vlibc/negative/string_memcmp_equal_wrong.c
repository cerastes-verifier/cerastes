// expect: error check @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_memcmp_sites.c
// Pins: 0075 item 14: the arrays differ at index 1 but the check claims `memcmp == 0`: check at the `CERASTES_CHECK`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: check at the marked check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void equal_locals(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 3};
  int r = memcmp(a, b, 2);
  CERASTES_CHECK(r == 0);  // <- here
  (void)r;
}

void unequal_locals(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 3};
  int r = memcmp(a, b, 2);
  CERASTES_CHECK(r != 0);
  (void)r;
}

int cmp_one(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 1) && cerastes_reads_range(b, 1))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 1) && cerastes_reads_range(b, 1) && ((r == 0) == (a[0] == b[0])))
{
  return memcmp(a, b, 1);
}
