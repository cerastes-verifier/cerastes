// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_enum_typeof_name.h:L9
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_enum_typeof_name.h:L10
// twin: tests/memory/static_header_typedef_name.cpp
// Pins: record 0076 item 8, question 841: a `typedef` of `__typeof__` gives an unnamed enumeration a name in the front end only: each file has its own object
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_enum_typeof_name.h"

int main(void)
{
  slot = S(0);
  bump();
  CERASTES_CHECK(slot == S(1));
  return 0;
}
