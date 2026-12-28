// A verified header of literal_lengths_raw.cpp: the functions that hold raw literals, apart from the test because scripts/mutate.py lexes no raw string literal
#include <cerastes.h>

int of_a_raw_literal()
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] char b[sizeof(R"(ab)")];
  return static_cast<int>(sizeof b);
}

int of_a_delimited_raw_literal()
    CERASTES_ENSURES(r, r == 5)
{
  [[maybe_unused]] char b[sizeof(R"x(a)"b)x")];
  return static_cast<int>(sizeof b);
}

int of_a_prefixed_raw_literal()
    CERASTES_ENSURES(r, r == 12)
{
  [[maybe_unused]] char b[sizeof(LR"(ab)")];
  return static_cast<int>(sizeof b);
}
