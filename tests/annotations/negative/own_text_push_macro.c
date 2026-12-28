// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23, c++20
// twin: tests/annotations/own_text_conditional_include.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#pragma push_macro` that a second header pops: the pop gives the macro the value this file saved
#include "../headers/own_text_push_base.h"
#pragma push_macro("N")  // <- here
#include "../headers/own_text_push_pop.h"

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
