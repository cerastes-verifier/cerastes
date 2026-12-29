// expect: rejected cerastes-unsupported_expression @ L11
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4, record 0020 question 1615: the size of a class of the C++ library stands refused inside an operand of an array bound too (24 for the front end's libc++, 32 for libstdc++, so that `r == 24` is wrong in the g++ build)
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 24)
{
  // the temporary is in an unevaluated operand and is never made
  [[maybe_unused]] int b[sizeof(std::string {})] = {};  // <- here
  return 24;
}
