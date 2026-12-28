// expect: rejected cerastes-unsupported_type @ L7
// expect: rejected cerastes-side_effect_not_evaluated @ L12
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: a callee whose type names a class of the C++ library. Its declaration is refused by itself (the first line); the second line is the operand, which stays refused: a rule that accepted the call would leave the first line alone
#include <array>
#include <cerastes.h>
std::array<int, 2> make();  // <- 1

int f()
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] int b[sizeof(make())] = {};  // <- 2
  return 8;
}
