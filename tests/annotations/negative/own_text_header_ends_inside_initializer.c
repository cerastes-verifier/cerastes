// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23
// c-only: C's tentative definition: C++ has no declaration of a const without a value
// twin: tests/annotations/own_text_last_header_body.c
// Pins: question 842 (record 0076, "Amended by S18"): a header that ends before the value of a constant its contract names, the value written below the include
#include "../headers/own_text_open_constant.h"  // <- here
3;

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
