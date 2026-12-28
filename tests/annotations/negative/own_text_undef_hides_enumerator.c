// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23, c++20
// twin: tests/annotations/own_text_define_below.c
// Pins: question 842 (record 0076, "Amended by S18"): an `#undef` of a header's macro that hides a header's enumerator: the second header's contract then reads the enumerator
#include "../headers/own_text_limit.h"
#undef LIMIT  // <- here
#include "../headers/own_text_limit_contract.h"

int cap(void)
{
  return 4;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 4);
  return 0;
}
