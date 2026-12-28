// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c++20
// twin: tests/annotations/own_text_last_header_namespace.cpp
// Pins: question 842 (record 0076, "Amended by S18"): an include wrapped in a namespace: the header's unqualified name is found inside it
#include <cerastes.h>
#include "../headers/own_text_versions.h"
namespace v1 {  // <- here
#include "../headers/own_text_wrap_contract.h"
}

extern "C" int cap(void)
{
  return 3;
}

int main()
{
  [[maybe_unused]] int v = v1::cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
