// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: a `#define` of a listed name inside a macro argument (directives in arguments are undefined behaviour in the standard; EDG accepts them silently: probed with cerastes-fe on the base): the operand is still an operand.  clang-21 and gcc accept it with -Wall -Wextra -Werror (checked, 2026-12-21)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies in both modes. UNSURE: the scan may or may not see the `#` inside the call as a directive.
#include <cerastes.h>
#define APPLY(x) x
APPLY(
#define __OPTIMIZE__ 1
)

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
