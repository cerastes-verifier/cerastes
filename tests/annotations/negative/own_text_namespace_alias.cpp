// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c++20
// twin: tests/annotations/own_text_using_below.cpp
// Pins: question 842 (record 0076, "Amended by S18"): a namespace alias above the include that the header's qualified name goes through
#include "../headers/own_text_versions.h"
namespace cfg = v1;  // <- here
#include "../headers/own_text_cfg_contract.h"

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
