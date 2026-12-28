// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_last_header_body.c
// Pins: question 842 (record 0076, "Amended by S18"): a header that ends inside its contract, finished below the include: the value is this file's
#include "../headers/own_text_open.h"  // <- here
3)]];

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
