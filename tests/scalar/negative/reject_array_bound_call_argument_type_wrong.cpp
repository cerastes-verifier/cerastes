// expect: rejected cerastes-side_effect_not_evaluated @ L12
// expect: frontend-warning expr_has_no_effect @ L12
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019 and C7: the arguments of a call in a bound stand on C7's list too, since they pick the overload; a comma is not on it, so the call is refused as it is outside a bound
// (the positive side, `one(1 + 2)`, is in the twin). The claim is the value of all three, so only the refusal fails the test
#include <cerastes.h>
int one(int k);

int f()
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int b[sizeof(one((0, 1))) / sizeof(int)] = {};  // <- here
  return 1;
}
