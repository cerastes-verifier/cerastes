// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 1021 in C++: comparisons and `true` in a condition that fit, and an unevaluated shift that would not, stay accepted. The twins: negative/pp_value_wraps_ok_wrong.cpp and the rejected tests negative/pp_value_wraps_*.cpp
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: verifies.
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
    CERASTES_ENSURES(r, r == 4)
{
  return A + B + C + D;
}
