// expect: rejected cerastes-unsupported_expression @ L10
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin under `sizeof` (newly accepted)
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  return sizeof(__remove_pointer(int*));  // <- here
}
