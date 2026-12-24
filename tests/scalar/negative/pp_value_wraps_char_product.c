// expect: rejected pp_value_wraps @ L10
// expect: native-ok
// mode: c23
// c-only: in C++20 the front end already rejects this condition with its own out-of-range error, before the pin move
// twin: tests/scalar/pp_value_wraps_ok.c
// Pins: a product of character constants that does not fit in 32 bits: 97 to the fifth is 8587340257 to a compiler and wraps for the front end, which takes the other branch. Native binary (clang-21 and gcc, -std=c23): `h()` returns 1; the claim 2 verified before the pin move
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: one error, `pp_value_wraps`, at the marked line.
#include <cerastes.h>

#if 'a' * 'a' * 'a' * 'a' * 'a' != 8587340257  // <- here
#define V 2
#else
#define V 1
#endif

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
