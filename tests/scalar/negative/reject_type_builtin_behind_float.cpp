// expect: rejected cerastes-unsupported_type @ L9
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a last gate: in a run with another refusal (here a `float` parameter) that one alone is reported, so a test of another rule keeps its lines. The reported line is the float's
#include <cerastes.h>

typedef __remove_pointer(int*) plain;

int f(float x)  // <- here
{
  return 0;
}
