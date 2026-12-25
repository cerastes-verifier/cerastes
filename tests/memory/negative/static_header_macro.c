// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_macro.h:L4
// mode: c23, c++20
// twin: tests/memory/static_header_own_macro_argument.c
// Pins: record 0076 item 8, question 841: a macro of the header writes the contract into this file: the name's token is the header's, whatever line it is expanded at
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_macro.h"

[[maybe_unused]] static int slot;

DECLARE_WHERE;

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
