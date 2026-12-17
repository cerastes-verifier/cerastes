// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (`__vlibc_bytes_equal` with its two `ensures`): `memcmp` of equal local arrays is 0 (the converse), of arrays that differ is not 0 (the first clause), and of two one-byte ranges `(r == 0) == (a[0] == b[0])` (both directions at one call)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void equal_locals(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 2};
  int r = memcmp(a, b, 2);
  CERASTES_CHECK(r == 0);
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
