// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_config_wrapper.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` that gives the bound of a header's array type, which the header's contract measures, its value
#define N 3  // <- here
#include "../headers/own_text_bound.h"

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
