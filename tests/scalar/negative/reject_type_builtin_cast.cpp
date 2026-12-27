// expect: rejected cerastes-unsupported_expression @ L10
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin in a functional cast (newly accepted)
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return __remove_pointer(int*)(0);  // <- here
}
