// expect: rejected cerastes-unsupported_expression @ L7
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin as the type of a first parameter (newly accepted)
#include <cerastes.h>

int f(__remove_pointer(int*) x)  // <- here
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
