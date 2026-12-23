// expect: rejected pp_value_wraps @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/pp_value_wraps_ok.c
// Pins: a shift of a character constant into the sign of 32 bits: `'a' << 25` is positive to a compiler and negative for the front end. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1; the claim 2 verified before the pin move
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: one error, `pp_value_wraps`, at the marked line.
#include <cerastes.h>

#if ('a' << 25) < 0  // <- here
#define V 2
#else
#define V 1
#endif

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
