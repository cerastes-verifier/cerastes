// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_element_above.h:L5
// mode: c23, c++20
// twin: tests/memory/static_header_constants.c
// Pins: record 0076 item 8, question 841: an element read of a `const` array that this file declares above the `#include`
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
static const int K[1] = {1};

#include "../headers/static_header_element_above.h"

int get(void)
{
  return K[0];
}
