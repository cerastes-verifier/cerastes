// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_definition.h:L7
// mode: c23, c++20
// twin: tests/memory/static_header_inline.c
// Pins: record 0076 item 8, question 841: a function with a body and external linkage: another file reads its contract about its own `static`
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_definition.h"

int *where(void)
{
  return &slot;
}
