// expect: error null-dereference @ L22
// mode: c23, c++20
// A callback that may be null: a call through it needs a proof that it is not.
// tag::source[]
#include <cerastes.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000);

struct counter {
  step_fn *step;
  int value;
};

void tick(struct counter *c)
    CERASTES_REQUIRES(cerastes_owns(*c))
    CERASTES_REQUIRES(0 <= c->value && c->value < 1000)
    CERASTES_ENSURES(cerastes_owns(*c))
{
  // c->step may be null here.
  c->value = c->step(c->value);
}
// end::source[]
