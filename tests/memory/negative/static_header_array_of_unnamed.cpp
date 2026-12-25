// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_array_of_unnamed.h:L7
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_array_of_unnamed.h:L8
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: an array whose element type is unnamed: the type has no linkage at depth, so each file has its own array
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_array_of_unnamed.h"

int main(void)
{
  slot[1].x = 0;
  bump();
  CERASTES_CHECK(slot[1].x == 1);
  return 0;
}
