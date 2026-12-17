// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: a string parameter copied into a local `char buf[16]` under `strlen(s) < 16` (the terminator fits), then `buf[0] == s[0]`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char first_copy(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) < 16)
    CERASTES_ENSURES(r, cerastes_string(s) && r == s[0])
{
  char buf[16];
  strcpy(buf, s);
  return buf[0];
}
