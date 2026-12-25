// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_variable.h:L7
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_variable.h:L8
// mode: c23, c++20
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a header's `static` variable in the `requires` and the `ensures` of a function without a body: each file has its own (once per name and clause)
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_variable.h"

int main(void)
{
  counter = 0;
  bump();
  CERASTES_CHECK(counter == 1);
  return 0;
}
