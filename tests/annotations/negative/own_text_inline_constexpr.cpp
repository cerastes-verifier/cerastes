// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c++20
// twin: tests/annotations/own_text_last_header_namespace.cpp
// Pins: question 842 (record 0076, "Amended by S18"): a C++ `inline constexpr` variable above the include that the header's contract names: it has external linkage, so question 841's rule passes it
inline constexpr int N = 3;  // <- here
#include "../headers/own_text_constexpr.h"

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
