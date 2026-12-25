// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_alias_name.h:L8
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_alias_name.h:L9
// twin: tests/memory/static_header_typedef_name.cpp
// Pins: record 0076 item 8, question 841: an alias declaration gives an unnamed structure a name in the front end only (g++): each file has its own object
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_alias_name.h"

int main(void)
{
  slot.x = 0;
  bump();
  CERASTES_CHECK(slot.x == 1);
  return 0;
}
