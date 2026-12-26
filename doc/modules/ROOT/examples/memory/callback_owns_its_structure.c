// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses `cerastes_owns(*self)` while the structure is incomplete (question 1019)
// A callback type that owns the structure that stores it, written before that structure is completed.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

struct counter;

typedef void tick_fn(struct counter *self)
    CERASTES_REQUIRES(cerastes_owns(*self))
    CERASTES_ENSURES(cerastes_owns(*self));

struct counter {
  tick_fn *tick;
  int n;
};

static void reset(struct counter *self)
    CERASTES_REQUIRES(cerastes_owns(*self))
    CERASTES_ENSURES(cerastes_owns(*self))
{
  self->n = 0;
}

int main(void)
{
  struct counter c = {reset, 3};
  c.tick(&c);
  return 0;
}
// end::source[]
