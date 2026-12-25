// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_owning_count.h:L4
// mode: c23
// c-only: C++ refuses an enumerator as the count of `owning(n)`
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: the count of an `owning(N)` is part of what a contract names: each file that includes the header declares its own `N`
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
enum { N = 1 };

#include "../headers/static_header_owning_count.h"

int main(void)
{
  int t[2] = {5, 5};
  put(t);
  CERASTES_CHECK(t[1] == 5);
  return 0;
}
