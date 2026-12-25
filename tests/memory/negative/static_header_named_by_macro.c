// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/static_header_own_macro_argument.c
// Pins: record 0076 item 8, question 841: the converse: the header's contract names what a macro of this file says; it is refused where the name's text stands, this `#define` (line corrected on the build, question 160)
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
[[maybe_unused]] static int slot;
#define WHICH_SLOT slot  // <- here

#include "../headers/static_header_named_by_macro.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
