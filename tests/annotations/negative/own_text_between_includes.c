// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23, c++20
// twin: tests/annotations/own_text_system_above.c
// Pins: question 842 (record 0076, "Amended by S18"): a declaration between two includes of user headers, which the second header's contract measures
#include "../headers/own_text_push_base.h"
typedef int T;  // <- here
#include "../headers/own_text_between.h"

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
