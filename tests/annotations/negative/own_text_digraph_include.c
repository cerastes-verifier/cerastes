// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_last_header_namespace.cpp
// Pins: question 842 (record 0076, "Amended by S18"): a `%:include` as the last opener: the `#define` above it is refused as above a `#include`
#define N 3  // <- here
%:include "../headers/own_text_value.h"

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
