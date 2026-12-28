// expect: rejected cerastes-side_effect_not_evaluated @ L9
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: a call of a lambda stays refused inside a bound, though its operator() is declared in this file
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] int b[sizeof([] { return 1; }())] = {};  // <- here
  return 4;
}
