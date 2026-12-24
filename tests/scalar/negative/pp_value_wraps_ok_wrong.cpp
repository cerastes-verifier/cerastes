// expect: error postcondition @ L33
// expect: native-ok
// mode: c++20
// twin: tests/scalar/pp_value_wraps_ok.cpp
// Pins: the twin of pp_value_wraps_ok.cpp: the claim 3 would need one of the four conditions to take the other branch.
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: one error, `postcondition`, at the marked line.
#include <cerastes.h>

#if (1 < 2) && true
#define A 1
#else
#define A 0
#endif
#if ((1 < 2) << 30) > 0
#define B 1
#else
#define B 0
#endif
#if 'a' == 97 && true == 1 && false == 0
#define C 1
#else
#define C 0
#endif
#if false && (true << 31) < 0
#define D 0
#else
#define D 1
#endif

int f()
    CERASTES_ENSURES(r, r == 3)
{
  return A + B + C + D;  // <- here
}
