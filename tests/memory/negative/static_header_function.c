// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_function.h:L12
// mode: c23, c++20
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a header's `static inline` function in the `ensures` of a function without a body
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_function.h"

int main(void)
{
  cb_t c = pick();
  CERASTES_CHECK(c == inc);
  return 0;
}
