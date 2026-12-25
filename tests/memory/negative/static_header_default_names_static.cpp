// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_default_names_static.h:L6
// twin: tests/memory/static_header_pure_constants.c
// Pins: record 0076 item 8, question 841: a default argument of a header's specification function names the header's `static`: the default arguments are walked
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_default_names_static.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
