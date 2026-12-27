// expect: rejected cerastes-config_macro_read @ L11
// mode: c23, c++20
// twin: tests/scalar/stdint_fast_types.c
// Pins: question 2027: `__INT_FAST16_TYPE__` is `short` to the front end and `long` to gcc 16; the declaration that names it is refused. The claim is the front
// end's size, so only the refusal fails the test
#include <cerastes.h>

unsigned long f(void)
    CERASTES_ENSURES(r, r == 2)
{
  [[maybe_unused]] __INT_FAST16_TYPE__ x;  // <- here
  return sizeof x;
}
