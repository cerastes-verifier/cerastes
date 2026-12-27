// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c++20
// twin: tests/annotations/own_text_using_below.cpp
// Pins: question 842 (record 0076, "Amended by S18"): a using-directive above the include: the header's unqualified name is found through it
#include "../headers/own_text_versions.h"
using namespace v1;  // <- here
#include "../headers/own_text_lim_contract.h"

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
