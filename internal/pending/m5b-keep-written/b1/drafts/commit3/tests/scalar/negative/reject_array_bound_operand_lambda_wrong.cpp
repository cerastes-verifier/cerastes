// expect: rejected cerastes-unsupported_expression @ L10
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4, record 0020 question 1608: a lambda stands refused inside a `sizeof` operand of an array bound too. The lambda is not called: a call is refused for its side effect first
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 1)
{
  // the closure of no capture is one byte, and nothing of it runs
  [[maybe_unused]] int b[sizeof([] {})] = {};  // <- here
  return 1;
}
