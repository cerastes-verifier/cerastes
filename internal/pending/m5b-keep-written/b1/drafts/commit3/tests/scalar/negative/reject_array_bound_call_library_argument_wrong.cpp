// expect: rejected cerastes-side_effect_not_evaluated @ L11
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: a call of the program stays refused when anything in the operand names a class of the C++ library, whose size the library chooses (24 for one, 32 for the other)
#include <string>
#include <cerastes.h>
int one(int k);

int f()
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int b[sizeof(one(static_cast<int>(sizeof(std::string))))] = {};  // <- here
  return 1;
}
