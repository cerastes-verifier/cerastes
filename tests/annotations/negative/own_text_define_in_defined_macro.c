// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_alias_across_headers.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` that a `defined` held in another header's macro body tests, in a second header: no token of `N` stands where it is tested
#define N  // <- here
#include "../headers/own_text_has_n.h"
#include "../headers/own_text_has_n_contract.h"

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
