// expect: error function-type:precondition @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_impl.c
// Pins: record 0076 items 4, 5: an implementer that needs one value less than the type allows (`x < INT_MAX` under a type that only says `x >= 0`): `function-type` at its conversion, the argument of a declared-only function
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r > x);

int step(int x)
    CERASTES_REQUIRES(x >= 0 && x < INT_MAX)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

void register_step(step_fn *s)
    CERASTES_ENSURES(true);

void use(void)
{
  register_step(step);  // <- here
}
