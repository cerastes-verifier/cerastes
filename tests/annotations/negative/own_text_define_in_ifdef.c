// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_conditional_include.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` that selects a header's contract through `#ifdef`, which leaves no macro record
#define N  // <- here
#include "../headers/own_text_ifdef.h"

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
