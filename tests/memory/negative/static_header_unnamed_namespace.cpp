// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_unnamed_namespace.h:L9
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a variable of a header's unnamed namespace has internal linkage too
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_unnamed_namespace.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
