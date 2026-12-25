// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_address.h:L7
// mode: c23, c++20
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: the address of a header's `static` variable in the `ensures` of a function without a body
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_address.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
