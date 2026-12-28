// expect: rejected cerastes-config_macro_read @ L11
// mode: c23, c++20
// twin: tests/scalar/stdint_fast_types.c
// Pins: question 2027: `__INT_FAST16_MAX__` is 32767 to the front end and clang 21 and 2^63 - 1 to gcc 16; the direct read is refused. The claim is the front
// end's value, so only the refusal fails the test
#include <cerastes.h>

long f(void)
    CERASTES_ENSURES(r, r == 32767)
{
  return __INT_FAST16_MAX__;  // <- here
}
