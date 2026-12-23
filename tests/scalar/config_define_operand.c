// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: writing a configuration macro is not reading it: `#undef` and `#define` operands of listed names, after the last include, are exempt (platform neutral: no system header follows to fortify)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies in both modes: no read, only operands [UNSURE: no other rule refuses a program's own definition of these names after the includes].
#include <cerastes.h>
#undef __OPTIMIZE__
#define __OPTIMIZE__ 1
#undef _FORTIFY_SOURCE
#define _FORTIFY_SOURCE 0

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
