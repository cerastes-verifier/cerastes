// expect: rejected cerastes-unsupported_expression @ L10
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4, record 0020 question 1611: a statement expression stands refused inside a `sizeof` operand of an array bound too
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 4)
{
  // the statement expression's value is an int
  [[maybe_unused]] int b[sizeof(({ int k = 1; k; }))] = {};  // <- here
  return 4;
}
