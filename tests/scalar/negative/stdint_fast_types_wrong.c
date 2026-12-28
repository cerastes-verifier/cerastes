// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/scalar/stdint_fast_types.c
// Pins: question 2027: the value of an object of `int_fast16_t` is 1000, not 999: the type of `<stdint.h>` is read
#include <stdint.h>
#include <cerastes.h>

int a_fast_object(void)
    CERASTES_ENSURES(r, r == 999)
{
  int_fast16_t x = 1000;
  return (int)x;  // <- here
}
