// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (question 616): `strlen` after `strcpy` needs no user `check`: `strcpy`'s `ensures` restates `dest[strlen(src)] == 0`, the ground term of the copied terminator
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


size_t copied_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  char src[4] = "abc";
  char dst[4];
  strcpy(dst, src);
  return strlen(dst);
}
