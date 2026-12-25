// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_unnamed_type.h:L7
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_unnamed_type.h:L8
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a header's variable of an unnamed structure type: the compilers give each file its own
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_unnamed_type.h"

int main(void)
{
  slot.x = 0;
  bump();
  CERASTES_CHECK(slot.x == 1);
  return 0;
}
