// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_last_header_defines.c
// Pins: question 842 (record 0076, "Amended by S18"): a header that ends in a declaration without `;`: the contract is written below the include
#include "../headers/own_text_no_semicolon.h"  // <- here
    CERASTES_ENSURES(r, r == 3);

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
