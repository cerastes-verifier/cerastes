// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_sizeof_type.h:L5
// mode: c23, c++20
// twin: tests/memory/static_header_constants.c
// Pins: record 0076 item 8, question 841: a `static` array named only inside a type's operand in the header's contract (`sizeof(__typeof__(buffer))`): the walk reads it too
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
[[maybe_unused]] static char buffer[4];

#include "../headers/static_header_sizeof_type.h"

int main(void)
{
  int r = length();
  CERASTES_CHECK(r == (int)sizeof buffer);
  return 0;
}
