// expect: rejected cerastes-side_effect_not_evaluated @ L17
// expect: frontend-warning set_but_not_used @ L12
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: a call through a function pointer stays refused: only a direct call names its callee.
#include <cerastes.h>
int one(int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

static int (*p)(int) = one;

int f()
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] int b[sizeof(p(1))] = {};  // <- here
  return 4;
}
