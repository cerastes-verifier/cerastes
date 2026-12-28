// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_declaration @ L12
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4, record 0020 question 1607: a run-time bound stands refused inside a `sizeof` operand of an array bound too, where the operand is a pointer and its size is a constant; the reports are those of the same operand outside a bound
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 8)
{
  // the operand is a pointer to an array of a run-time number of elements
  [[maybe_unused]] int b[sizeof((int (*)[n])0)] = {};  // <- here
  return 8;
}
