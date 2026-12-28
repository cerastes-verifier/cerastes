// expect: error postcondition @ L15
// expect: error postcondition @ L22
// mode: c++20
// twin: tests/scalar/literal_raw_over_lines.cpp
// Pins: question 2025, the must-fail side of literal_raw_over_lines.cpp: the accepted literals keep the compilers' lengths, so another claim is reported
#include <cerastes.h>

#define ID(x) x
#define ONE_LINE R"(a\ b)"

unsigned long of_a_macro_on_one_line()
    CERASTES_ENSURES(r, r == 4)
{
  char b[sizeof(ONE_LINE)];
  return sizeof(b);  // <- here
}

unsigned long of_a_macros_argument_on_one_line()
    CERASTES_ENSURES(r, r == 4)
{
  char b[sizeof(ID(R"(a\ b)"))];
  return sizeof(b);  // <- here
}
