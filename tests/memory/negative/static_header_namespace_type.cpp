// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_namespace_type.h:L10
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_namespace_type.h:L11
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a header's variable whose type stands in an unnamed namespace: the compilers give each file its own
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_namespace_type.h"

int main(void)
{
  slot.x = 0;
  bump();
  CERASTES_CHECK(slot.x == 1);
  return 0;
}
