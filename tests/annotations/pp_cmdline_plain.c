// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: -DVAL=1
// Pins: 0074 item 18, the preprocessor channel (the twin that must NOT be refused): a command-line macro with a plain value (`-DVAL=1`, through `// verify-options:`) is no channel: the program verifies only if the option reaches the program (`VAL` defaults to 2 for the ordinary compilers, which fail the `ensures` if they ran it: the native-ok compile only builds it). The twin of negative/pp_cmdline_*.c
// Pre-registered from Audit G2, before any run: verifies in both modes (the value is not `__COUNTER__` or `_Pragma`)
#include <cerastes.h>

#ifndef VAL
#define VAL 2
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_CHECK(g == 0);
  return VAL;
}
