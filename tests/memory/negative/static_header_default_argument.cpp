// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_default_argument.h:L4
// twin: tests/memory/static_header_pure_constants.c
// Pins: record 0076 item 8, question 841: a default argument that this file adds to a header's specification function: the header's contract means what each file writes
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_default_argument_spec.h"

static bool ok(int x, int n = 2);

#include "../headers/static_header_default_argument.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
