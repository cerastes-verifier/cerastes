// expect: rejected cerastes-side_effect_not_evaluated @ L10
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: a callee of the C++ library stays refused in a bound: its return type is the library's choice
#include <algorithm>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int b[sizeof(std::max(1, 2))] = {};  // <- here
  return 1;
}
