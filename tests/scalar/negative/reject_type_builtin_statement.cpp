// expect: rejected cerastes-unsupported_expression @ L10
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin as the type of a statement (newly accepted by the merged front end)
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  __remove_pointer(int*) x = 0;  // <- here
  return x;
}
