// expect: verified
// expect: native-ok
// mode: c23, c++20
// A callback kept in a structure: the contract of its type says what a call needs and gives.
// tag::type[]
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000);

struct counter {
  step_fn *step;
  int value;
};

void tick(struct counter *c)
    CERASTES_REQUIRES(cerastes_owns(*c) && c->step != NULL)
    CERASTES_REQUIRES(0 <= c->value && c->value < 1000)
    CERASTES_ENSURES(cerastes_owns(*c) && c->step == cerastes_old(c->step))
    CERASTES_ENSURES(0 <= c->value && c->value <= 1000)
{
  c->value = c->step(c->value);
}
// end::type[]

// tag::use[]
static int add_one(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return x + 1;
}

static int halve(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return x / 2;
}

void slow_down(struct counter *c)
    CERASTES_REQUIRES(cerastes_owns(*c) && c->step != NULL)
    CERASTES_ENSURES(cerastes_owns(*c) && c->step != NULL)
{
  if (c->step == add_one) {
    c->step = halve;
  }
}

int main(void)
{
  struct counter c = {add_one, 0};
  tick(&c);
  CERASTES_CHECK(c.step == add_one);
  slow_down(&c);
  CERASTES_CHECK(c.step != NULL);
  return 0;
}
// end::use[]
