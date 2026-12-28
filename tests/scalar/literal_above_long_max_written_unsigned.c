// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 2038 (A), the accepted side: the largest decimal integer without a `u`, the usual spelling `-9223372036854775807 - 1` of the smallest `long long`, and integers above it written with `u`, in hexadecimal, octal or binary, or by `UINT64_C` or a macro of the program that appends the `u`, have one type for the front end, gcc and clang. The twin:
// negative/literal_above_long_max_written_unsigned_wrong.c
#include <stdint.h>
#include <cerastes.h>

#define APPENDS_U(n) n##u

long long of_the_smallest_long_long()
    CERASTES_ENSURES(r, r == -9223372036854775807 - 1)
{
  return -9223372036854775807 - 1;
}

unsigned long of_the_largest_signed_decimal()
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(9223372036854775807);
}

int of_a_decimal_with_u()
    CERASTES_ENSURES(r, r == 1)
{
  return ~9223372036854775808u > 0 ? 1 : 0;
}

int of_the_largest_with_ull()
    CERASTES_ENSURES(r, r == 1)
{
  return 18446744073709551615ull > 0 ? 1 : 0;
}

int of_a_hexadecimal()
    CERASTES_ENSURES(r, r == 1)
{
  return ~0x8000000000000000 > 0 ? 1 : 0;
}

unsigned long of_an_octal_and_a_binary()
    CERASTES_ENSURES(r, r == 16)
{
  return sizeof(01000000000000000000000) + sizeof(0b1000000000000000000000000000000000000000000000000000000000000000);
}

int of_a_constant_macro_that_appends_u(void)
    CERASTES_ENSURES(r, r == 1)
{
  return UINT64_C(9223372036854775808) > 0 ? 1 : 0;
}

int of_the_offset_basis_of_fnv(void)
    CERASTES_ENSURES(r, r == 1)
{
  return UINT64_C(14695981039346656037) > 9223372036854775807 ? 1 : 0;
}

int of_a_program_macro_that_appends_u(void)
    CERASTES_ENSURES(r, r == 1)
{
  return APPENDS_U(9223372036854775808) > 0 ? 1 : 0;
}
