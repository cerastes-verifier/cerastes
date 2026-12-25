// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_constant_above_const.h:L5
// mode: c23, c++20
// twin: tests/memory/static_header_constants.c
// Pins: record 0076 item 8, question 841: a `static const int` that this file declares above the `#include` and the header's contract names: each file writes its own value
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
static const int limit = 1;

#include "../headers/static_header_constant_above_const.h"

int main(void)
{
  int r = measure();
  CERASTES_CHECK(r == 1);
  return 0;
}
