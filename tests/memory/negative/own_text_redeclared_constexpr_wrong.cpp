// expect: error precondition @ L16
// mode: c++20
// twin: tests/memory/own_text_redeclared_constexpr.cpp
// Pins: question 1718 (record 0076, "Amended by S18", item 27): off by one over the header's `x <= 100`: the constant is 3
#include "../headers/own_text_redeclared_constexpr.h"

constexpr int own_text_limit = 3;

int limit_twice(int x)
{
  return x + x;
}

int main()
{
  [[maybe_unused]] int got = limit_twice(own_text_limit + 98);  // <- here
  CERASTES_CHECK(got == 6);
  return 0;
}
