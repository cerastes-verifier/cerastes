// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_function_of_alias_type.h:L18
// twin: tests/memory/static_header_typedef_name.cpp
// Pins: record 0076 item 8, question 841: a function whose parameter's type only an alias declaration names: each file has its own function (g++)
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_function_of_alias_type.h"

int main(void)
{
  struct holder h = {nullptr};
  arm(&h);
  CERASTES_CHECK(h.cb == tag);
  return 0;
}
