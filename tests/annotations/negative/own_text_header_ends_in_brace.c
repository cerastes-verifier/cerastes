// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23
// c-only: a compound literal
// twin: tests/annotations/own_text_last_header_body.c
// Pins: question 842 (record 0076, "Amended by S18"): a header whose last token is the `}` of a compound literal, the expression finished below the include: a `}` alone ends nothing
#include "../headers/own_text_open_brace.h"  // <- here
 + 2;

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
