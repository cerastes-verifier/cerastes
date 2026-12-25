// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_function_of_unnamed_type.h:L20
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a function whose parameter's type stands in an unnamed namespace: each file has its own function
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_function_of_unnamed_type.h"

int main(void)
{
  struct holder h = {nullptr};
  set(&h);
  CERASTES_CHECK(h.cb == tag);
  return 0;
}
