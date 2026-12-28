// expect: error postcondition @ L13
// expect: error postcondition @ L19
// expect: error postcondition @ L25
// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/scalar/literal_above_long_max_written_unsigned.c
// Pins: question 2038 (A), the must-fail side of literal_above_long_max_written_unsigned.c: the accepted integers keep their values, so another claim is reported
#include <cerastes.h>

int of_a_decimal_with_u()
    CERASTES_ENSURES(r, r == 0)
{
  return ~9223372036854775808u > 0 ? 1 : 0;  // <- here
}

int of_a_hexadecimal()
    CERASTES_ENSURES(r, r == 0)
{
  return ~0x8000000000000000 > 0 ? 1 : 0;  // <- here
}

unsigned long of_the_largest_signed_decimal()
    CERASTES_ENSURES(r, r == 16)
{
  return sizeof(9223372036854775807);  // <- here
}

long long of_the_smallest_long_long()
    CERASTES_ENSURES(r, r == -9223372036854775807)
{
  return -9223372036854775807 - 1;  // <- here
}
