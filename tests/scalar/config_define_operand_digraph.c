// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: the digraph `%:` is `#`: `%:undef` and `%:define` operands of a listed name are exempt too (if the text scan does not know the digraph it reads the operand as a read: a false positive, fail closed, to report)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies in both modes. UNSURE: the scan may not treat `%:` as a directive.
#include <cerastes.h>
%:undef __OPTIMIZE__
%:define __OPTIMIZE__ 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
