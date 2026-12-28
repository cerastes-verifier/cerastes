// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 2025, the accepted side: a raw string literal on one line of a `#define` or as a macro's argument, and one over a line's end that stands outside a directive and is no value of the program (the message of a `static_assert`, with a
// backslash before the line's end too). The front end, g++ 16 and clang 21 agree on each length. The twin: negative/literal_raw_over_lines_wrong.cpp. The functions whose bodies hold a raw literal stand in headers/literal_raw_over_lines.h: scripts/mutate.py lexes no raw string literal
#include <cerastes.h>
#include "headers/literal_raw_over_lines.h"

#define ONE_LINE R"(a\ b)"

unsigned long of_a_macro_on_one_line()
    CERASTES_ENSURES(r, r == 5)
{
  char b[sizeof(ONE_LINE)];
  return sizeof(b);
}

int main()
    CERASTES_ENSURES(r, r == 0)
{
  return static_cast<int>(of_a_macro_on_one_line() + of_a_macros_argument_on_one_line()) + of_a_message_over_two_lines() - 11;
}
