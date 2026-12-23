// expect: rejected pp_value_wraps @ tests/scalar/headers/pp_value_wraps.h:L2
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/pp_value_wraps_ok.c
// Pins: the condition stands in a header of the program: the error names the header's line. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1; the claim 2 verified before the pin move
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: one error, `pp_value_wraps`, at the header's marked line.
#include <cerastes.h>
#include "../headers/pp_value_wraps.h"

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return PP_VALUE_WRAPS_V;
}
