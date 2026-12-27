// expect: rejected cerastes-unsupported_expression @ tests/scalar/headers/type_builtin.h:L2
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a builtin in a header of the program is reported in the header
#include <cerastes.h>
#include "../headers/type_builtin.h"

int f(header_int x)
{
  return x;
}
