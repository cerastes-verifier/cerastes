// expect: rejected cerastes-side_effect_not_evaluated @ L11
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: another effect in the operand stays refused, here an argument of the call that nothing runs
#include <cerastes.h>
int one(int k);

int f(int x)
    CERASTES_REQUIRES(x == 1)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] int b[sizeof(one(x++))] = {};  // <- here
  return 4;
}
