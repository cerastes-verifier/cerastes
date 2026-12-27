// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23, c++20
// twin: tests/annotations/own_text_conditional_include.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#pragma pop_macro` in the file that restores a value a header had saved: the second header's contract reads it
#include "../headers/own_text_pop_base.h"
#pragma pop_macro("N")  // <- here
#include "../headers/own_text_pop_contract.h"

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
