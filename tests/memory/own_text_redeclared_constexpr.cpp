// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): C++: the header declares `extern const int`, this file defines it `constexpr`: the variable's type is the same
#include "headers/own_text_redeclared_constexpr.h"

constexpr int own_text_limit = 3;

int limit_twice(int x)
{
  return x + x;
}

int main()
{
  [[maybe_unused]] int got = limit_twice(own_text_limit);
  CERASTES_CHECK(got == 6);
  return 0;
}
