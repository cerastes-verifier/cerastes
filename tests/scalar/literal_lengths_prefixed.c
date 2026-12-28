// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084, half B session b2 part 3 (a): the length of a literal with a prefix is accepted in an array's size, with the count of gcc 16, clang 21 and the front end (`L"ab"` 12, `u8"ab"` 3, `u"ab"` 6, `U"ab"` 12).
// The twin: negative/literal_lengths_prefixed_wrong.c
#include <cerastes.h>

int of_a_wide_literal(void)
    CERASTES_ENSURES(r, r == 12)
{
  [[maybe_unused]] char b[sizeof(L"ab")];
  return (int)sizeof b;
}

int of_a_utf8_literal(void)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] char b[sizeof(u8"ab")];
  return (int)sizeof b;
}

int of_a_two_byte_literal(void)
    CERASTES_ENSURES(r, r == 6)
{
  [[maybe_unused]] char b[sizeof(u"ab")];
  return (int)sizeof b;
}

int of_a_four_byte_literal(void)
    CERASTES_ENSURES(r, r == 12)
{
  [[maybe_unused]] char b[sizeof(U"ab")];
  return (int)sizeof b;
}

int of_a_joined_prefixed_literal(void)
    CERASTES_ENSURES(r, r == 20)
{
  [[maybe_unused]] char b[sizeof(L"ab" "cd")];
  return (int)sizeof b;
}
