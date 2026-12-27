// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c++20
// twin: tests/annotations/own_text_last_header_namespace.cpp
// Pins: question 842 (record 0076, "Amended by S18"): an `inline namespace` declared empty above the include decides which member the header's qualified name finds
namespace lib { inline namespace v1 {} }  // <- here
#include "../headers/own_text_lib.h"
#include "../headers/own_text_lib_contract.h"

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
