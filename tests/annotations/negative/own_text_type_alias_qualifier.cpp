// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c++20
// twin: tests/annotations/own_text_using_below.cpp
// Pins: question 842 (record 0076, "Amended by S18"): a type alias above the include that the header's qualified name goes through: the IL drops the qualifier
#include "../headers/own_text_traits.h"
using cfg = v1::kinds;  // <- here
#include "../headers/own_text_kind_contract.h"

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
