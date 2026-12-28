// expect: rejected cerastes-side_effect_not_evaluated @ L13
// expect: frontend-warning set_but_not_used @ L7
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4: a `sizeof` operand inside an array bound is accepted only as it is accepted outside a bound, where a side effect in it is refused (record 0020 item 4)
#include <cerastes.h>

static int x = 1;

int f()
    CERASTES_ENSURES(r, r == 4)
{
  // x keeps its value: the operand is only measured
  [[maybe_unused]] int b[sizeof(x++)] = {};  // <- here
  return 4;
}
