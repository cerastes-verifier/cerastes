// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/stdint_fast_types.c
// Pins: question 2027: `#if __INT_FAST16_MAX__ > 32767` takes another branch under gcc 16 than under the front end; the read is refused. The claim is the front
// end's branch, so only the refusal fails the test
#include <cerastes.h>

#if __INT_FAST16_MAX__ > 32767  // <- here
#define WIDE 1
#else
#define WIDE 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return WIDE;
}
