// expect: rejected cerastes-unsupported_expression @ L7
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin as the type of a global (accepted before the pin move too)
#include <cerastes.h>

const __remove_pointer(int*) g = 3;  // <- here

int f(void)
{
  return g;
}
