// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected pragma_* tests (a rejected twin does not count for the twin rule)
// Pins: 0017, the amendment: the words of an accepted pragma are not expanded (gcc 16, clang 21 and the front end read them as written, table T-P), so a `#define` of one of them does not change the line: accepted
// Pre-registered from record 0017 (the amendment of 2026-12-26) and T-P before the code: verifies
#include <cerastes.h>

#define push pop

#pragma GCC diagnostic push
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
#pragma GCC diagnostic pop
