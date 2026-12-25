// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_spec_callee.h:L6
// mode: c23, c++20
// twin: tests/memory/static_header_pure_constants.c
// Pins: record 0076 item 8, question 841: a header's specification function calls one that this file declares above the `#include`: the body is entered
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include <cerastes.h>

CERASTES_PURE static bool ok2(int x)
{
  return x == 2;
}

#include "../headers/static_header_spec_callee.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
