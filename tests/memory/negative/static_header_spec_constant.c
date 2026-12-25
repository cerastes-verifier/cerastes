// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_spec_constant.h:L6
// mode: c23, c++20
// twin: tests/memory/static_header_pure_constants.c
// Pins: record 0076 item 8, question 841: a header's specification function names a constant that this file declares above the `#include`
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
enum { N = 2 };

#include "../headers/static_header_spec_constant.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
