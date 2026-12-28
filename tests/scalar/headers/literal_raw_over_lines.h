// A verified header of literal_raw_over_lines.cpp: the functions whose bodies hold a raw literal, apart from the test because scripts/mutate.py lexes no raw string literal
#include <cerastes.h>

#define ID(x) x

unsigned long of_a_macros_argument_on_one_line()
    CERASTES_ENSURES(r, r == 5)
{
  char b[sizeof(ID(R"(a\ b)"))];
  return sizeof(b);
}

int of_a_message_over_two_lines()
    CERASTES_ENSURES(r, r == 1)
{
  static_assert(true, R"(a
b)");
  static_assert(true, ID(R"(a\
b)"));
  return 1;
}
