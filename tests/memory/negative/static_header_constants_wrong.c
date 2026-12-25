// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/static_header_constants.c
// Pins: record 0076 item 8, question 841: the header's constant bounds the result by `<=`, not by `<` (off by one)
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_constants.h"

int first(void)
{
  return 1;
}

int main(void)
{
  [[maybe_unused]] int r = measure();
  CERASTES_CHECK(r < LIMIT);  // <- here
  return first() - 1;
}
