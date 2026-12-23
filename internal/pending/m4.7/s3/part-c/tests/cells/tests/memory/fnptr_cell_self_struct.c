// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a structure whose member's function type takes a pointer to that structure: the type reader does not recurse; the call passes the structure itself (a plain type gives no atom)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct counter;

typedef int get_fn(const struct counter *self);

struct counter {
  get_fn *get;
  int value;
};

static int value_of(const struct counter *self)
{
  (void)self;
  return 1;
}

int use(void)
{
  struct counter c = {value_of, 5};
  return c.get != NULL && c.value == 5;
}

int call(const struct counter *c)
    CERASTES_REQUIRES(cerastes_reads(c->get) && c->get != NULL)
    CERASTES_ENSURES(r, cerastes_reads(c->get))
{
  return c->get(c);
}
