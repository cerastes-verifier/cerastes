// expect: error postcondition @ L11
// expect: error postcondition @ L18
// twin: tests/scalar/literal_lengths_raw.cpp
// Pins: record 0084, half B session b2 part 3 (a): a raw literal's length is its own, so a claim of another one is reported
#include <cerastes.h>

int of_a_raw_literal()
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char b[sizeof(R"(ab)")];
  return static_cast<int>(sizeof b);  // <- here
}

int of_a_prefixed_raw_literal()
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] char b[sizeof(LR"(ab)")];
  return static_cast<int>(sizeof b);  // <- here
}
