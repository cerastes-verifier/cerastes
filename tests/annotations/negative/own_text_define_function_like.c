// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_config_wrapper.c
// Pins: question 842 (record 0076, "Amended by S18"): a function-like `#define` above the include that the header's contract invokes
#define OWN_TEXT_LIM(x) 3  // <- here
#include "../headers/own_text_fnlike.h"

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
