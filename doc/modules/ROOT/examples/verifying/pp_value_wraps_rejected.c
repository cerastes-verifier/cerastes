// expect: rejected pp_value_wraps @ L10
// expect: native-ok
// mode: c23, c++20
// A compiler computes the condition in 64 bits, where `'a' << 25` is positive; cerastes's front end computes the character constant in 32, where it does not fit. The condition is rejected at its line.
// Derived from tests/scalar/negative/pp_value_wraps_char_shift.c.
// tag::source[]
#include <cerastes.h>

// 'a' << 25 does not fit in 32 bits.
#if ('a' << 25) < 0
#define SIGN 1
#else
#define SIGN 0
#endif

int sign(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SIGN;
}
// end::source[]
