// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_array_bound.h:L5
// mode: c23, c++20
// twin: tests/memory/static_header_constants.c
// Pins: record 0076 item 8, question 841: an enumerator that this file declares, named only in an array bound of the header's contract
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
enum { N = 2 };

#include "../headers/static_header_array_bound.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
