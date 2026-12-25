// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_inline_function.h:L7
// twin: tests/memory/static_header_inline.c
// Pins: record 0076 item 8, question 841: a C++ `inline` function of a header has external linkage and one definition, and names a different `static` in every file
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_inline_function.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
