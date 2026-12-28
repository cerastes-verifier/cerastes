// expect: rejected cerastes-side_effect_not_evaluated @ L15
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: a call through a function pointer stays refused: only a direct call names its callee. The message and category are to be measured on Commit 3's build (question 160)
#include <cerastes.h>
int one(int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

int f()
    CERASTES_ENSURES(r, r == 4)
{
  int (*p)(int) = one;
  [[maybe_unused]] int b[sizeof(p(1))] = {};  // <- here
  return 4;
}
