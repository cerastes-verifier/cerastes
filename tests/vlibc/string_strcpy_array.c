// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcpy` from one local array to another, the bytes read back (`dst[1] == 'b'`) and through the returned pointer (`p[2] == 'c'`, `__r == dest`), and from the front of a larger array into a disjoint part of the same array (`&a[4]`)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char copy_abc(void)
    CERASTES_ENSURES(r, r == 'c')
{
  char src[4] = "abc";
  char dst[4];
  char *p = strcpy(dst, src);
  CERASTES_CHECK(dst[1] == 'b');
  return p[2];
}

void copy_within(void)
{
  char a[8] = "abc";
  strcpy(&a[4], a);
  CERASTES_CHECK(a[4] == 'a');
}
