// expect: error check @ L11
// mode: c23, c++20
// twin: tests/memory/static_header_pure_constants.c
// Pins: record 0076 item 8, question 841: the header's function bounds the result by `<=`, not by `<` (off by one)
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_pure_constants.h"

int main(void)
{
  [[maybe_unused]] int r = measure();
  CERASTES_CHECK(r < LIMIT);  // <- here
  return 0;
}
