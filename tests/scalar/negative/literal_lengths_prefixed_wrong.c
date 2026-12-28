// expect: error postcondition @ L12
// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/scalar/literal_lengths_prefixed.c
// Pins: record 0084, half B session b2 part 3 (a): the accepted length is the compilers', so a claim of the bytes' count is reported
#include <cerastes.h>

int of_a_wide_literal(void)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] char b[sizeof(L"ab")];
  return (int)sizeof b;  // <- here
}

int of_a_utf8_literal(void)
    CERASTES_ENSURES(r, r == 6)
{
  [[maybe_unused]] char b[sizeof(u8"ab")];
  return (int)sizeof b;  // <- here
}
