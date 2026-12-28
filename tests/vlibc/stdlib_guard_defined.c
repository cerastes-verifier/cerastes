// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0083 item 4 (b): the shim's <stdlib.h> reads the platform's header before its own guard, so a program that defines VLIBC_STDLIB_H gets the platform's header (EXIT_FAILURE) and only loses the contracts
// Pre-registered from record 0083 item 4 (b), before any run of this file: verifies
#define VLIBC_STDLIB_H
#include <stdlib.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef EXIT_FAILURE
  return 1;
#else
  return 2;
#endif
}
