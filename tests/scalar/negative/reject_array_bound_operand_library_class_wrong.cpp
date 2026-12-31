// expect: rejected cerastes-unsupported_expression @ L11
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4: a temporary of a class of the C++ library under `sizeof` in an array bound is more than a constant of the bound and stays refused, though the size of the class by its name is accepted (record 0083 item 7). `r == 24` is wrong with libstdc++, where the size is 32.
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 24)
{
  // the temporary is in an unevaluated operand and is never made
  [[maybe_unused]] int b[sizeof(std::string {})] = {};  // <- here
  return 24;
}
