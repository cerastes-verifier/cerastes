// expect: rejected cerastes-unsupported_expression @ L7
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin in a typedef (accepted before the pin move too)
#include <cerastes.h>

typedef __remove_pointer(int*) plain;  // <- here

int f(plain x)
{
  return x;
}
