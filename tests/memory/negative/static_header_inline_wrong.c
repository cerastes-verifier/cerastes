// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/static_header_inline.c
// Pins: record 0076 item 8, question 841: the caller's `check` of the file's own counter is off by one
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_inline.h"

int main(void)
{
  counter = 0;
  bump_own();
  CERASTES_CHECK(counter == 2);  // <- here
  return 0;
}
