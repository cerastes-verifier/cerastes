// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_includes_first.c
// Pins: question 842 (record 0076, "Amended by S18"): a typedef above the include that the header's contract measures
typedef int T;  // <- here
#include "../headers/own_text_size.h"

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
