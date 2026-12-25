// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_redeclared.h:L8
// mode: c23, c++20
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a `static` function that the header declares and this file defines: one declaration stands in the header, so every file that includes it has its own
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_redeclared.h"

static int inc(int x)
{
  return x > 0 ? 1 : 0;
}

int main(void)
{
  cb_fn *c = get();
  CERASTES_CHECK(c == inc);
  return 0;
}
