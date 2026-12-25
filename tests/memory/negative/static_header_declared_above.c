// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_declared_above.h:L5
// mode: c23, c++20
// twin: tests/memory/static_header_own_tick.c
// Pins: record 0076 item 8, question 841: a `static` written above the `#include`, named by the header's contract: every declaration is here, the name is not
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
[[maybe_unused]] static int slot;

#include "../headers/static_header_declared_above.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
