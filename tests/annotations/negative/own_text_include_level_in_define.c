// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_config_wrapper.c
// Pins: question 842 (record 0076, "Amended by S18"): `__INCLUDE_LEVEL__` in the body of a header's `#define` that its contract invokes
#include "../headers/own_text_level_body.h"  // <- here

int cap(void)
{
  return 1;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 1);
  return 0;
}
