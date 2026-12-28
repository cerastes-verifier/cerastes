// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_config_wrapper.c
// Pins: question 842 (record 0076, "Amended by S18"): `__BASE_FILE__` in the body of a header's `#define`, used or not: it names this file
#include "../headers/own_text_base_file.h"  // <- here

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
