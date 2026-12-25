// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_spec_function.h:L7
// mode: c23, c++20
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a specification function that the header only declares: each file writes a body of its own
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_spec_function.h"

CERASTES_PURE static bool ok(int x)
{
  return x == 2;
}

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
