// expect: error precondition @ L24
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/function_pointer.c
// Pins: record 0076 items 6 and 9: the type's `requires` over an argument read from the same structure as the member called: `c->value < 1000` is not known
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000);

struct counter {
  step_fn *step;
  int value;
};

void tick(struct counter *c)
    CERASTES_REQUIRES(cerastes_owns(*c) && c->step != NULL)
    CERASTES_REQUIRES(0 <= c->value && c->value <= 1000)
    CERASTES_ENSURES(cerastes_owns(*c))
{
  c->value = c->step(c->value);  // <- here
}
