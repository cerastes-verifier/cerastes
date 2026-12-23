// expect: rejected pp_value_wraps @ L8
// mode: c23, c++20
// twin: tests/scalar/pp_value_wraps_ok.c
// Pins: `-1 > 0u`: the signed operand is converted to the unsigned type and wraps (record 0022); both readings take the same branch. `h()` returns 2 in the binary as claimed.
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: one error, `pp_value_wraps`, at the marked line.
#include <cerastes.h>

#if -1 > 0u  // <- here
#define V 2
#else
#define V 1
#endif

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
