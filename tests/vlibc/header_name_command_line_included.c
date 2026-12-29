// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: -DARM=vlibc_abs
// Pins: record 0083 item 10: a command-line macro's body that names a name only cerastes sees is accepted where an include line of the program names the header that declares it.
#include <vlibc/stdlib.h>

#ifndef ARM
#define ARM abs
#endif

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
  return ARM(1);
}
